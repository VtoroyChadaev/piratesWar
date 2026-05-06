#ifndef BATTLE_HPP
#define BATTLE_HPP
// Realize later

#include "../Ships/ship.hpp"
#include "../Ships/military_ship.hpp"
#include "../Mission/pirates_service.hpp"
#include "../Mission/escort_service.hpp"

class Battle {
private:
    PiratesService *pirates_service_ = nullptr;
    EscortService *escort_service_ = nullptr;

public:
    Battle() {};
    Battle(const vector::Vector<MilitaryShip>& military_ships,
           const vector::Vector<Ship>& transports,
           const PiratesService *pirates_service,
           const EscortService *escort_service);

    void set_pirates(PiratesService *pirates_service);
    void set_escort(EscortService *escort_service);
    void handle_ship_damage();// How???
    void print_status() const;
};

#endif // BATTLE_HPP

