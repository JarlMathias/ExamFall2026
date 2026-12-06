// =============================================================================
//  mini_anno_model.cpp
//
//  Equations of Mini_Anno_Prototype_8.stmx, sector by sector.
//
//  Each equation carries the original STELLA equation in a comment. Keep the
//  order of arithmetic operations identical to STELLA when editing: with
//  IEEE-754 doubles, (a + b) + c and a + (b + c) can differ in the last bit.
// =============================================================================
#include "mini_anno_model.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <random>
#include <initializer_list>
#include <stdexcept>

namespace mini_anno {

namespace {

// ---- Park-Miller "minimal standard" random number generator -----------------
// All products stay below 2^53, so double arithmetic is exact and gives the
// same sequence as integer arithmetic (and as STELLA or a spreadsheet).
constexpr double kParkMillerModulus = 2147483647.0;    // 2^31 - 1
constexpr double kParkMillerMultiplier = 16807.0;
constexpr double kSeedScramblingMultiplier = 48271.0;
constexpr double kSeedScramblingModulus = 2147483646.0;

// ---- Journey logic ------------------------------------------------------------
// A boat counts as "close to its harbour" (exposed to storms and pirates, held
// by a storm) on the first and last quarter of a leg. The 1e-9 margins make the
// thresholds immune to rounding in the accumulated journey value.
constexpr double kNearHarbourOutboundLimit = 0.250000001;
constexpr double kNearHarbourInboundLimit = 2.749999999;
constexpr double kArrivalTolerance = 0.000000001;

// Journey stage values (see "Boat N Journey" documentation).
constexpr double kJourneyInHarbour = 0.0;
constexpr double kJourneyAtResourceSite = 1.0;
constexpr double kJourneyLeavingSite = 2.0;
constexpr double kJourneyAtMarket = 3.0;

// ---- Leg distances --------------------------------------------------------------
constexpr double kFirstLegBaseDistance = 18.0;      // from home to the resource site
constexpr double kFirstLegDistancePerResource = 6.0;
constexpr double kLegBaseDistance = 20.0;           // between harbour and resource site
constexpr double kLegDistancePerResourceGap = 6.0;
constexpr double kLegDistancePerHarbour = 3.0;

// ---- Economy ---------------------------------------------------------------------
constexpr double kFullHealth = 100.0;               // HP of a new boat
constexpr double kSpeedUpgradeBonus = 0.25;         // +25 % boat speed
constexpr double kCapacityUpgradeBonus = 5.0;       // +5 cargo
constexpr double kOwnHarbourPriceBonus = 0.25;      // +25 % at the resource's own harbour
constexpr double kFeaturedHarbourPriceBonus = 0.5;  // +50 % at the featured harbour
constexpr double kMonumentConveyorCapacity = 1.0;   // conveyor capacity in the .stmx

// ---- STELLA built-in functions -------------------------------------------------

/// STELLA MOD: remainder with the sign of the divisor (floored modulo).
/// All operands in this model are non-negative, where it equals std::fmod.
double stellaMod(double dividend, double divisor) {
    double remainder = std::fmod(dividend, divisor);
    if (remainder != 0.0 && ((remainder < 0.0) != (divisor < 0.0))) {
        remainder += divisor;
    }
    return remainder;
}

/// STELLA INT: largest whole number less than or equal to the argument.
double stellaInt(double value) { return std::floor(value); }

/// STELLA logical results are the numbers 1 (true) and 0 (false).
double asNumber(bool condition) { return condition ? 1.0 : 0.0; }

/// A uniflow (STELLA flow without the biflow option) can never be negative.
double uniflow(double value) { return std::max(0.0, value); }

/// Next number of the Park-Miller generator:  (16807 * previous) MOD (2^31 - 1)
double nextRandomNumber(double previous) {
    return stellaMod(kParkMillerMultiplier * previous, kParkMillerModulus);
}

// ---- Boat helper equations (identical for the four boat sectors) --------------

/// Boats on the first or last quarter of a leg are close to their harbour.
/// STELLA: (Boat_N_Journey <= 0.250000001 OR Boat_N_Journey >= 2.749999999)
bool isNearHarbour(double journey) {
    return journey <= kNearHarbourOutboundLimit || journey >= kNearHarbourInboundLimit;
}

/// STELLA: Boat_N_Health = 0 OR Boat_N_Health + Boat_N_Health_Change * DT <= 0
/// True for an empty slot and for a boat that sinks during this time step.
bool isEmptyOrSinking(double health, double healthChange, double timeStep) {
    return health == 0.0 || health + healthChange * timeStep <= 0.0;
}

/// "Boat N Collection Rate": collection rate of the resource the boat is after.
double collectionRateFor(double resource, const ModelParameters& p) {
    if (resource == resource_code::kTuna) {
        return p.collectionRateTuna;
    }
    if (resource == resource_code::kPearls) {
        return p.collectionRatePearls;
    }
    if (resource == resource_code::kDriftwood) {
        return p.collectionRateDriftwood;
    }
    return 0.0;
}

/// Base price of a resource (used inside "Boat N Unit Price").
double basePriceFor(double resource, const ModelParameters& p) {
    if (resource == resource_code::kTuna) {
        return p.priceTuna;
    }
    if (resource == resource_code::kPearls) {
        return p.pricePearls;
    }
    if (resource == resource_code::kDriftwood) {
        return p.priceDriftwood;
    }
    return 0.0;
}

/// "Boat N Leg Distance"
/// STELLA: IF Harbour = 0 THEN 18 + 6 * Resource
///         ELSE 20 + 6 * ABS(Harbour - Resource) + 3 * Harbour
double legDistanceFor(double harbour, double resource) {
    if (harbour == 0.0) {
        return kFirstLegBaseDistance + kFirstLegDistancePerResource * resource;
    }
    return kLegBaseDistance + kLegDistancePerResourceGap * std::abs(harbour - resource) +
           kLegDistancePerHarbour * harbour;
}

/// "Boat N Unit Price": +25 % at the resource's own harbour, +50 % when featured.
/// STELLA: IF Harbour = 0 THEN 0 ELSE (base price) * (1 + (IF Harbour = Resource
///         THEN 0.25 ELSE 0) + (IF Harbour = Featured_Harbour THEN 0.5 ELSE 0))
double unitPriceFor(double harbour, double resource, double featuredHarbour,
                    const ModelParameters& p) {
    if (harbour == 0.0) {
        return 0.0;
    }
    const double ownHarbourBonus = (harbour == resource) ? kOwnHarbourPriceBonus : 0.0;
    const double featuredBonus = (harbour == featuredHarbour) ? kFeaturedHarbourPriceBonus : 0.0;
    return basePriceFor(resource, p) * (1.0 + ownHarbourBonus + featuredBonus);
}

/// Step of a sailing leg towards `legEnd` (1 = resource site, 3 = market).
/// The last step lands exactly on the leg end, so no rounding error can make a
/// boat arrive a second early or late.
/// STELLA: IF legEnd - Journey <= Boat_Speed / Leg_Distance * DT + 0.000000001
///         THEN (legEnd - Journey) / DT ELSE Boat_Speed / Leg_Distance
double sailingStep(double legEnd, double journey, double boatSpeed, double legDistance,
                   double timeStep) {
    if (legEnd - journey <= boatSpeed / legDistance * timeStep + kArrivalTolerance) {
        return (legEnd - journey) / timeStep;
    }
    return boatSpeed / legDistance;
}

/// Net flow of a stock, summed the way STELLA does: (sum of inflows) - (sum of outflows).
double netFlow(std::initializer_list<double> inflows, std::initializer_list<double> outflows) {
    double totalInflow = 0.0;
    for (const double inflow : inflows) {
        totalInflow += inflow;
    }
    double totalOutflow = 0.0;
    for (const double outflow : outflows) {
        totalOutflow += outflow;
    }
    return totalInflow - totalOutflow;
}

}  // namespace

// =============================================================================
//  Construction and initial values
// =============================================================================

MiniAnnoModel::MiniAnnoModel(const ModelParameters& parameters, const SimulationSettings& settings)
    : parameters_(parameters), settings_(settings) {
    if (settings_.timeStep <= 0.0) {
        throw std::invalid_argument("DT must be positive");
    }
    if (settings_.stopTime <= settings_.startTime) {
        throw std::invalid_argument("Stop time must be after start time");
    }
    reset();
}

void MiniAnnoModel::reset() {
    const ModelParameters& p = parameters_;
    stocks_ = ModelStocks{};
    nonNegativeStockAdjustments_ = 0;

    // Random Generator State =
    //   (48271 * (1 + (INT(ABS(Random_Seed)) MOD 2147483646))) MOD 2147483647
    stocks_.randomGeneratorState = stellaMod(
        kSeedScramblingMultiplier *
            (1.0 + stellaMod(stellaInt(std::abs(p.randomSeed)), kSeedScramblingModulus)),
        kParkMillerModulus);

    stocks_.gold = p.startingGold;  // Gold = Starting_Gold
    stocks_.speedLevel = 0.0;
    stocks_.capacityLevel = 0.0;
    stocks_.elapsedTime = 0.0;
    stocks_.soldAtHarbour.fill(0.0);

    // Monument In Construction: conveyor, transit time Build_Duration, capacity 1.
    stocks_.monumentInConstruction =
        Conveyor(p.buildDuration, kMonumentConveyorCapacity, settings_.timeStep, 0.0);
    stocks_.monumentCompleted = 0.0;

    // The player starts with one boat in slot 1 (Boat 1 Health = 100).
    for (BoatStocks& boat : stocks_.boats) {
        boat = BoatStocks{};
    }
    stocks_.boats[0].health = kFullHealth;
}

// =============================================================================
//  Auxiliaries and flows at time t
// =============================================================================

ModelVariables MiniAnnoModel::evaluate(double time) const {
    const ModelParameters& p = parameters_;
    const ModelStocks& s = stocks_;
    const double dt = settings_.timeStep;

    ModelVariables v;
    v.time = time;

    // ---- ECONOMY: game status ---------------------------------------------
    // Game Result = IF Monument_Completed >= 1 THEN 1
    //               ELSE IF TIME >= Time_Limit THEN -1 ELSE 0
    if (s.monumentCompleted >= 1.0) {
        v.gameResult = 1.0;
    } else if (time >= p.timeLimit) {
        v.gameResult = -1.0;
    } else {
        v.gameResult = 0.0;
    }
    // Game Active = IF Game_Result = 0 THEN 1 ELSE 0
    v.gameActive = asNumber(v.gameResult == 0.0);
    const bool gameIsActive = (v.gameActive == 1.0);

    // ---- RANDOM PLAYER -----------------------------------------------------
    // Five numbers per second, chained: boat 1, 2, 3, 4, then pirates.
    double previousNumber = s.randomGeneratorState;
    for (BoatVariables& boat : v.boats) {
        boat.randomNumber = nextRandomNumber(previousNumber);
        previousNumber = boat.randomNumber;

        // Boat N Resource Choice = 1 + INT(3 * Random_Number_Boat_N / 2147483647)
        boat.resourceChoice = 1.0 + stellaInt(3.0 * boat.randomNumber / kParkMillerModulus);
        // Boat N Harbour Choice = 1 + (INT(9 * Random_Number_Boat_N / 2147483647) MOD 3)
        boat.harbourChoice =
            1.0 + stellaMod(stellaInt(9.0 * boat.randomNumber / kParkMillerModulus), 3.0);
        
        v.randomNumberPirates = nextRandomNumber(previousNumber);
        v.randomNumberEvent   = nextRandomNumber(v.randomNumberPirates);   // new

        // the generator state must now advance to the LAST number
        v.randomGeneratorUpdate = (v.randomNumberEvent - s.randomGeneratorState) / dt;
    }
    v.randomNumberPirates = nextRandomNumber(previousNumber);

    // Random Generator Update = (Random_Number_Pirates - Random_Generator_State) / DT
    v.randomGeneratorUpdate = (v.randomNumberPirates - s.randomGeneratorState) / dt;

    
    
    // Pirate Attack = IF Game_Active = 1 AND (TIME = Pirate_1_Time OR TIME = Pirate_2_Time)
    //   AND Random_Number_Pirates / 2147483647 < Pirate_Success_Chance THEN 1 ELSE 0 
    v.pirateAttack =
            asNumber(gameIsActive && (s.gold >= s.numberOfPirates*1000) &&
                     v.randomNumberPirates / kParkMillerModulus < p.pirateSuccessChance);
    //Adds one to the number of pirates if there is a pirate attack
    
    // Storm Onset = IF Game_Active = 1 AND (TIME = Storm_1_Start OR TIME = Storm_2_Start)
    //               THEN 1 ELSE 0
    
    // Event Harbour = chooses a random harbour where the event is taking place
    const bool stormStarts =
    time == p.storm1Start || time == p.storm2Start || time == p.storm3Start;
    if (stormStarts || v.pirateAttack == 1.0) {
        v.eventHarbour = 1.0 + stellaInt(3.0 * v.randomNumberEvent / kParkMillerModulus);
    } else {
        v.eventHarbour = 0.0;
    }
    v.stormOnset = asNumber(gameIsActive && stormStarts);
    
    // ---- EVENT CALENDAR ----------------------------------------------------
        // Storm Harbour = IF Game_Active = 0 THEN 0
        //   ELSE IF TIME >= Storm_1_Start AND TIME < Storm_1_Start + Storm_Duration THEN 1
        //   ELSE IF TIME >= Storm_2_Start AND TIME < Storm_2_Start + Storm_Duration THEN 2 ELSE 0
        if (v.gameActive == 0.0) {
            v.stormHarbour = 0.0;
        } else if ((time >= p.storm1Start && time < p.storm1Start + p.stormDuration) || 
            (time >= p.storm2Start && time < p.storm2Start + p.stormDuration) ||
            (time >= p.storm3Start && time < p.storm3Start + p.stormDuration)) {
                if (v.eventHarbour == 1.0) v.lastStormVar = 1;
                if (v.eventHarbour == 2.0) v.lastStormVar = 2;
                if (v.eventHarbour == 3.0) v.lastStormVar = 3;
            v.stormHarbour = s.lastStorm;
        } else {
            v.lastStormVar = -1*s.lastStorm;
            v.stormHarbour = 0.0;
        }
    // ---- MARKETS -------------------------------------------------------------
    // Featured Harbour = 1 + (INT(TIME / Market_Period) MOD 3)
    v.featuredHarbour = 1.0 + stellaMod(stellaInt(time / p.marketPeriod), 3.0);

    // ---- ECONOMY: fleet --------------------------------------------------------
    // Fleet Size = (IF Boat_1_Health > 0 THEN 1 ELSE 0) + ... + (IF Boat_4_Health > 0 ...)
    v.fleetSize = 0.0;
    for (const BoatStocks& boat : s.boats) {
        v.fleetSize += asNumber(boat.health > 0.0);
    }

    // Empty Slot = IF Boat_1_Health = 0 THEN 1 ELSE IF Boat_2_Health = 0 THEN 2 ... ELSE 0
    v.emptySlot = 0.0;
    for (int boatIndex = 0; boatIndex < kNumberOfBoats; ++boatIndex) {
        if (s.boats[boatIndex].health == 0.0) {
            v.emptySlot = boatIndex + 1.0;
            break;
        }
    }

    // Boat Price = Base_Boat_Cost + Boat_Cost_Step * Fleet_Size
    v.boatPrice = p.baseBoatCost + p.boatCostStep * v.fleetSize;
    //Settin the boat speed
    v.boatSpeed = p.baseBoatSpeed + (p.baseBoatSpeed * (1 + ((-28*(pow(2, s.speedLevel))+108*s.speedLevel)/65)/p.baseBoatSpeed));
    // Cargo Limit = Base_Carrying_Capacity + 5 * Capacity_Level
    v.cargoLimit = p.baseCarryingCapacity + kCapacityUpgradeBonus * s.capacityLevel;

    // ---- MONUMENT: status ---------------------------------------------------------
    // Monument Started = Monument_In_Construction + Monument_Completed
    v.monumentStarted = s.monumentInConstruction.contents() + s.monumentCompleted;
    // Sold at All Harbours = IF Sold_at_Harbour_1 = 1 AND ..._2 = 1 AND ..._3 = 1 THEN 1 ELSE 0
    v.soldAtAllHarbours = asNumber(s.soldAtHarbour[0] == 1.0 && s.soldAtHarbour[1] == 1.0 &&
                                   s.soldAtHarbour[2] == 1.0);

    // ---- DECISION PLAN (scripted build order) ---------------------------------------
    // Purchase Request = IF Fleet_Size < Boat_Target THEN Empty_Slot
    //   ELSE IF Speed_Level < Speed_Target THEN 5
    //   ELSE IF Capacity_Level < Capacity_Target THEN 6 ELSE 0
    if (v.fleetSize < p.boatTarget) {
        v.purchaseRequest = v.emptySlot;
    } else if (s.speedLevel < p.speedTarget) {
        v.purchaseRequest = purchase_code::kSpeedUpgrade;
    } else if (s.capacityLevel < p.capacityTarget) {
        v.purchaseRequest = purchase_code::kCapacityUpgrade;
    } else if (s.speedLevel < (p.speedTarget)*2) {
      v.purchaseRequest = purchase_code::kSpeedUpgrade2;  
    } else if (s.capacityLevel < (p.capacityTarget)*2) {
        v.purchaseRequest = purchase_code::kCapacityUpgrade2;
    } else {
        v.purchaseRequest = purchase_code::kNothing;
    }

    // Monument Request = IF Fleet_Size >= Boat_Target AND Speed_Level >= Speed_Target
    //   AND Capacity_Level >= Capacity_Target THEN 1 ELSE 0
    v.monumentRequest = asNumber(v.fleetSize >= p.boatTarget && s.speedLevel >= p.speedTarget &&
                                 s.capacityLevel >= p.capacityTarget);

    // ---- ECONOMY: purchase rule ---------------------------------------------------------
    // Purchase Order = IF Game_Active = 0 OR Monument_Started = 1 THEN 0
    //   ELSE IF Gold >= Boat_Price AND ((Purchase_Request = 1 AND Boat_1_Health = 0) OR ...
    //                                   (Purchase_Request = 4 AND Boat_4_Health = 0))
    //        THEN Purchase_Request
    //   ELSE IF Purchase_Request = 5 AND Speed_Level = 0 AND Gold >= Speed_Price THEN 5
    //   ELSE IF Purchase_Request = 6 AND Capacity_Level = 0 AND Gold >= Capacity_Price THEN 6
    //   ELSE 0
    bool requestsAnEmptySlot = false;
    for (int boatIndex = 0; boatIndex < kNumberOfBoats; ++boatIndex) {
        if (v.purchaseRequest == boatIndex + 1.0 && s.boats[boatIndex].health == 0.0) {
            requestsAnEmptySlot = true;
        }
    }
    if (v.gameActive == 0.0 || v.monumentStarted == 1.0) {
        v.purchaseOrder = purchase_code::kNothing;
    } else if (s.gold >= v.boatPrice && requestsAnEmptySlot) {
        v.purchaseOrder = v.purchaseRequest;
    } else if (v.purchaseRequest == purchase_code::kSpeedUpgrade && s.speedLevel == 0.0 &&
               s.gold >= p.speedPrice) {
        v.purchaseOrder = purchase_code::kSpeedUpgrade;
    } else if (v.purchaseRequest == purchase_code::kCapacityUpgrade && s.capacityLevel == 0.0 &&
               s.gold >= p.capacityPrice) {
        v.purchaseOrder = purchase_code::kCapacityUpgrade;
    } else if (v.purchaseRequest == purchase_code::kSpeedUpgrade2 && s.speedLevel == 1.0 &&
                s.gold >= p.speedPrice*2) {
        v.purchaseOrder = purchase_code::kSpeedUpgrade2; 
    } else if (v.purchaseRequest == purchase_code::kCapacityUpgrade2 && s.capacityLevel == 1.0 &&
                s.gold >= p.capacityPrice*2) {
        v.purchaseOrder = purchase_code::kCapacityUpgrade2;
    }
    else {
        v.purchaseOrder = purchase_code::kNothing;
    }

    // ---- BOATS, part 1: auxiliaries that depend only on the boat's own stocks ----
    for (int boatIndex = 0; boatIndex < kNumberOfBoats; ++boatIndex) {
        const BoatStocks& stock = s.boats[boatIndex];
        BoatVariables& boat = v.boats[boatIndex];

        boat.collectionRate = collectionRateFor(stock.resource, p);
        boat.legDistance = legDistanceFor(stock.harbour, stock.resource);
        boat.unitPrice = unitPriceFor(stock.harbour, stock.resource, v.featuredHarbour, p);

        // Boat N Event = IF Game_Active = 1 AND Health > 0 AND Harbour = Event_Harbour
        //   AND (close to harbour) THEN (IF Storm_Onset = 1 THEN Storm_Cargo_Loss
        //   ELSE IF Pirate_Attack = 1 THEN -1 ELSE 0) ELSE 0
        if (gameIsActive && stock.health > 0.0 && stock.harbour == v.eventHarbour &&
            isNearHarbour(stock.journey)) {
            if (v.stormOnset == 1.0) {
                boat.event = p.stormCargoLoss;
            } else if (v.pirateAttack == 1.0) {
                boat.event = 1.0;
            } else {
                boat.event = 0.0;
            }
        } else {
            boat.event = 0.0;
        }
    }

    // ---- EVENT CALENDAR: protected boat (needs every boat's event) ------------------
    // Protected Boat = IF any boat afloat is NOT hit (Health > 0 AND Event <> -1) THEN 0
    //   ELSE the lowest-numbered boat afloat (0 if none)
    bool someBoatAfloatIsSafe = false;
    for (int boatIndex = 0; boatIndex < kNumberOfBoats; ++boatIndex) {
        if (s.boats[boatIndex].health > 0.0 && v.boats[boatIndex].event != -1.0) {
            someBoatAfloatIsSafe = true;
        }
    }
    v.protectedBoat = 0.0;
    if (!someBoatAfloatIsSafe) {
        for (int boatIndex = 0; boatIndex < kNumberOfBoats; ++boatIndex) {
            if (s.boats[boatIndex].health > 0.0) {
                v.protectedBoat = boatIndex + 1.0;
                break;
            }
        }
    }

    // ---- BOATS, part 2: flows ----------------------------------------------------------
    for (int boatIndex = 0; boatIndex < kNumberOfBoats; ++boatIndex) {
        const BoatStocks& stock = s.boats[boatIndex];
        BoatVariables& boat = v.boats[boatIndex];
        const double boatNumber = boatIndex + 1.0;

        // Boat N Health Change = IF Game_Active = 0 THEN 0
        //   ELSE IF Purchase_Order = N THEN 100 / DT
        //   ELSE IF Boat_N_Event = -1 AND Protected_Boat <> N THEN -Boat_N_Health / DT ELSE 0
        if (v.gameActive == 0.0) {
            boat.healthChange = 0.0;
        } else if (v.purchaseOrder == boatNumber) {
            boat.healthChange = kFullHealth / dt;
        } else if (boat.event == -1.0 && v.protectedBoat != boatNumber) {
            boat.healthChange = -stock.health / dt;
        } else {
            boat.healthChange = 0.0;
        }

        const bool emptyOrSinking = isEmptyOrSinking(stock.health, boat.healthChange, dt);

        // Boat N Journey Change: sail out, harvest until full, sail to market, sell, repeat.
        //   IF Game_Active = 0 THEN 0
        //   ELSE IF (empty or sinking) THEN -Journey / DT
        //   ELSE IF Resource = 0 THEN 0
        //   ELSE IF Storm_Harbour > 0 AND Harbour = Storm_Harbour AND (close) THEN 0
        //   ELSE IF Journey < 1 THEN (sailing step towards 1)
        //   ELSE IF Journey < 2 THEN (IF Cargo >= Cargo_Limit THEN (2 - Journey) / DT ELSE 0)
        //   ELSE IF Journey < 3 THEN (sailing step towards 3)
        //   ELSE -Journey / DT
        if (v.gameActive == 0.0) {
            boat.journeyChange = 0.0;
        } else if (emptyOrSinking) {
            boat.journeyChange = -stock.journey / dt;
        } else if (stock.resource == resource_code::kNone) {
            boat.journeyChange = 0.0;
        } else if (v.stormHarbour > 0.0 && stock.harbour == v.stormHarbour &&
                   isNearHarbour(stock.journey)) {
            boat.journeyChange = 0.0;  // held by the storm
        } else if (stock.journey < kJourneyAtResourceSite) {
            boat.journeyChange = sailingStep(kJourneyAtResourceSite, stock.journey, v.boatSpeed,
                                             boat.legDistance, dt);
        } else if (stock.journey < kJourneyLeavingSite) {
            boat.journeyChange =
                (stock.cargo >= v.cargoLimit) ? (kJourneyLeavingSite - stock.journey) / dt : 0.0;
        } else if (stock.journey < kJourneyAtMarket) {
            boat.journeyChange =
                sailingStep(kJourneyAtMarket, stock.journey, v.boatSpeed, boat.legDistance, dt);
        } else {
            boat.journeyChange = -stock.journey / dt;  // sold: back to "in harbour"
        }

        // Boat N Harvest = IF Game_Active = 1 AND Health > 0 AND Journey = 1
        //   THEN (IF Cargo_Limit - Cargo <= Collection_Rate * DT + 0.000000001
        //         THEN MAX(0, Cargo_Limit - Cargo) / DT ELSE Collection_Rate) ELSE 0
        if (gameIsActive && stock.health > 0.0 && stock.journey == kJourneyAtResourceSite) {
            if (v.cargoLimit - stock.cargo <= boat.collectionRate * dt + kArrivalTolerance) {
                boat.harvest = std::max(0.0, v.cargoLimit - stock.cargo) / dt;
            } else {
                boat.harvest = boat.collectionRate;
            }
        } else {
            boat.harvest = 0.0;
        }

        // Boat N Sale = IF Game_Active = 1 AND NOT (empty or sinking) AND Journey = 3
        //   AND Harbour <> Storm_Harbour THEN Cargo * (1 - MAX(0, Event)) / DT ELSE 0
        if (gameIsActive && !emptyOrSinking && stock.journey == kJourneyAtMarket &&
            stock.harbour != v.stormHarbour) {
            boat.sale = stock.cargo * (1.0 - std::max(0.0, boat.event)) / dt;
        } else {
            boat.sale = 0.0;
        }

        // Boat N Cargo Change = IF Game_Active = 0 THEN 0
        //   ELSE IF (empty or sinking) THEN -Cargo / DT
        //   ELSE Harvest - Sale - Cargo * MAX(0, Event) / DT
        if (v.gameActive == 0.0) {
            boat.cargoChange = 0.0;
        } else if (emptyOrSinking) {
            boat.cargoChange = -stock.cargo / dt;
        } else {
            boat.cargoChange =
                boat.harvest - boat.sale - stock.cargo * std::max(0.0, boat.event) / dt;
        }

        // Boat N Harbour Change = IF Game_Active = 0 THEN 0
        //   ELSE IF (empty or sinking) THEN -Harbour / DT
        //   ELSE IF Journey = 1 AND Cargo >= Cargo_Limit THEN (Harbour_Choice - Harbour) / DT
        //   ELSE 0
        if (v.gameActive == 0.0) {
            boat.harbourChange = 0.0;
        } else if (emptyOrSinking) {
            boat.harbourChange = -stock.harbour / dt;
        } else if (stock.journey == kJourneyAtResourceSite && stock.cargo >= v.cargoLimit) {
            boat.harbourChange = (boat.harbourChoice - stock.harbour) / dt;
        } else {
            boat.harbourChange = 0.0;
        }

        // Boat N Resource Change = IF Game_Active = 0 THEN 0
        //   ELSE IF (empty or sinking) THEN -Resource / DT
        //   ELSE IF Journey + Journey_Change * DT = 0 THEN (Resource_Choice - Resource) / DT
        //   ELSE 0
        if (v.gameActive == 0.0) {
            boat.resourceChange = 0.0;
        } else if (emptyOrSinking) {
            boat.resourceChange = -stock.resource / dt;
        } else if (stock.journey + boat.journeyChange * dt == kJourneyInHarbour) {
            boat.resourceChange = (boat.resourceChoice - stock.resource) / dt;
        } else {
            boat.resourceChange = 0.0;
        }
    }

    // ---- ECONOMY: cash flows (uniflows) ----------------------------------------------------
    // Trade Income = Boat_1_Sale * Boat_1_Unit_Price + ... + Boat_4_Sale * Boat_4_Unit_Price
    double tradeIncome = 0.0;
    for (const BoatVariables& boat : v.boats) {
        tradeIncome += boat.sale * boat.unitPrice;
    }
    v.tradeIncome = uniflow(tradeIncome);

    // Purchase Spending = IF Purchase_Order = 0 THEN 0 ELSE IF Purchase_Order <= 4
    //   THEN Boat_Price / DT ELSE IF Purchase_Order = 5 THEN Speed_Price / DT
    //   ELSE Capacity_Price / DT
    if (v.purchaseOrder == purchase_code::kNothing) {
        v.purchaseSpending = 0.0;
    } else if (v.purchaseOrder <= kNumberOfBoats) {
        v.purchaseSpending = uniflow(v.boatPrice / dt);
    } else if (v.purchaseOrder == purchase_code::kSpeedUpgrade) {
        v.purchaseSpending = uniflow(p.speedPrice / dt);
    } else if (v.purchaseOrder == purchase_code::kCapacityUpgrade) {
        v.purchaseSpending = uniflow(p.capacityPrice / dt);
    } else if (v.purchaseOrder == purchase_code::kSpeedUpgrade2) {
        v.purchaseSpending = uniflow(p.speedPrice*2 / dt);
    } else {
        v.purchaseSpending = uniflow(p.capacityPrice*2 / dt);
    }
    

    // Speed Research = IF Purchase_Order = 5 THEN 1 / DT ELSE 0
    v.speedResearch = uniflow(v.purchaseOrder == purchase_code::kSpeedUpgrade ? 1.0 / dt : 0.0);
    v.speedResearch2 = uniflow(v.purchaseOrder == purchase_code::kSpeedUpgrade2 ? 1.0 / dt : 0.0);
    // Capacity Research = IF Purchase_Order = 6 THEN 1 / DT ELSE 0
    v.capacityResearch =
        uniflow(v.purchaseOrder == purchase_code::kCapacityUpgrade ? 1.0 / dt : 0.0);
    v.capacityResearch2 =
        uniflow(v.purchaseOrder == purchase_code::kCapacityUpgrade2 ? 1.0 / dt : 0.0);

    // ---- MONUMENT: harbour sale records -----------------------------------------------------
    // Record Sale at Harbour K = IF Game_Active = 1 AND Sold_at_Harbour_K = 0 AND
    //   ((Boat_1_Harbour = K AND Boat_1_Sale > 0) OR ... ) THEN 1 / DT ELSE 0
    for (int harbourIndex = 0; harbourIndex < kNumberOfHarbours; ++harbourIndex) {
        const double harbourNumber = harbourIndex + 1.0;
        bool soldHereNow = false;
        for (int boatIndex = 0; boatIndex < kNumberOfBoats; ++boatIndex) {
            if (s.boats[boatIndex].harbour == harbourNumber && v.boats[boatIndex].sale > 0.0) {
                soldHereNow = true;
            }
        }
        const bool recordSale = gameIsActive && s.soldAtHarbour[harbourIndex] == 0.0 && soldHereNow;
        v.recordSaleAtHarbour[harbourIndex] = uniflow(recordSale ? 1.0 / dt : 0.0);
    }

    // ---- MONUMENT: construction -----------------------------------------------------------------
    // Can Start Monument = IF Sold_at_All_Harbours = 1 AND
    //   Gold - Purchase_Spending * DT >= Monument_Cost AND Monument_Started = 0 THEN 1 ELSE 0
    v.canStartMonument = asNumber(v.soldAtAllHarbours == 1.0 &&
                                  s.gold - v.purchaseSpending * dt >= p.monumentCost &&
                                  v.monumentStarted == 0.0);

    // Start Monument = IF Game_Active = 1 AND Monument_Request = 1 AND
    //   Can_Start_Monument = 1 THEN 1 / DT ELSE 0     (inflow of the conveyor)
    const double requestedStart = uniflow(
        (gameIsActive && v.monumentRequest == 1.0 && v.canStartMonument == 1.0) ? 1.0 / dt : 0.0);
    v.startMonument = s.monumentInConstruction.admissibleInflowRate(requestedStart);
    if (v.startMonument != requestedStart) {
        ++v.constraintAdjustments;  // conveyor full: never happens in this model
    }

    // Monument Payment = Start_Monument * Monument_Cost
    v.monumentPayment = uniflow(v.startMonument * p.monumentCost);

    // Finish Monument: outflow of the conveyor, computed by STELLA from the conveyor.
    v.finishMonument = s.monumentInConstruction.outflowRate();

    // Clock Rate = Game_Active
    v.clockRate = uniflow(v.gameActive);

    return v;
}

// =============================================================================
//  Euler integration: stocks(t + DT) = stocks(t) + DT * (inflows - outflows)
// =============================================================================

double MiniAnnoModel::integrateNonNegativeStock(double stock, double netFlowValue) {
    const double nextValue = stock + settings_.timeStep * netFlowValue;
    if (nextValue < 0.0) {
        ++nonNegativeStockAdjustments_;
        return 0.0;
    }
    return nextValue;
}

void MiniAnnoModel::integrate(const ModelVariables& v) {
    const double dt = settings_.timeStep;
    ModelStocks& s = stocks_;

    // Random Generator State (not non-negative): inflow Random Generator Update
    s.randomGeneratorState = s.randomGeneratorState + dt * netFlow({v.randomGeneratorUpdate}, {});

    // Gold: inflow Trade Income; outflows Purchase Spending, Monument Payment
    s.gold = integrateNonNegativeStock(
        s.gold, netFlow({v.tradeIncome}, {v.purchaseSpending, v.monumentPayment}));

    s.speedLevel = integrateNonNegativeStock(s.speedLevel, netFlow({v.speedResearch, v.speedResearch2}, {}));
    s.capacityLevel = integrateNonNegativeStock(s.capacityLevel, netFlow({v.capacityResearch, v.capacityResearch2}, {}));
    s.elapsedTime = integrateNonNegativeStock(s.elapsedTime, netFlow({v.clockRate}, {}));

    for (int harbourIndex = 0; harbourIndex < kNumberOfHarbours; ++harbourIndex) {
        s.soldAtHarbour[harbourIndex] = integrateNonNegativeStock(
            s.soldAtHarbour[harbourIndex], netFlow({v.recordSaleAtHarbour[harbourIndex]}, {}));
    }

    // Conveyor: Start Monument enters, Finish Monument (front slot) leaves.
    s.monumentInConstruction.advance(v.startMonument);
    s.monumentCompleted =
        integrateNonNegativeStock(s.monumentCompleted, netFlow({v.finishMonument}, {}));

    for (int boatIndex = 0; boatIndex < kNumberOfBoats; ++boatIndex) {
        BoatStocks& boat = s.boats[boatIndex];
        const BoatVariables& flows = v.boats[boatIndex];
        boat.resource = integrateNonNegativeStock(boat.resource, netFlow({flows.resourceChange}, {}));
        boat.health = integrateNonNegativeStock(boat.health, netFlow({flows.healthChange}, {}));
        boat.cargo = integrateNonNegativeStock(boat.cargo, netFlow({flows.cargoChange}, {}));
        boat.journey = integrateNonNegativeStock(boat.journey, netFlow({flows.journeyChange}, {}));
        boat.harbour = integrateNonNegativeStock(boat.harbour, netFlow({flows.harbourChange}, {}));
    }
    
    s.numberOfPirates = integrateNonNegativeStock(s.numberOfPirates, netFlow({v.pirateAttack}, {}));
    s.lastStorm = integrateNonNegativeStock(s.numberOfPirates, netFlow({v.lastStormVar}, {}));
}

}  // namespace mini_anno
