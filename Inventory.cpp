#include "Inventory.h"

bool Inventory::add(ItemType type, int amount) {
    if (type == ItemType::None || amount <= 0) return false; // Nothing to add

    // Stack onto an existing slot
    int existing = findSlot(type);
    if (existing != -1) {
        if (isStackable(type)) slots[existing].count += amount;
        return true;
    }

    // Otherwise use the first empty slot
    for (int i = 0; i < SLOTS; i++) {
        if (slots[i].type == ItemType::None) {
            slots[i].type = type;
            slots[i].count = isStackable(type) ? amount : 1;
            return true;
        }
    }
    return false; // inventory full
}

bool Inventory::remove(ItemType type, int amount) {
    int slot = findSlot(type);
    if (slot == -1 || slots[slot].count < amount) return false;
    slots[slot].count -= amount;
    if (slots[slot].count == 0) {slots[slot] = ItemStack{};} // Empty the slot
    return true;
}

int Inventory::count(ItemType type) const {
    int slot = findSlot(type);
    return slot == -1 ? 0 : slots[slot].count;
}

void Inventory::select(int slot) {
    if (slot >= 0 && slot < SLOTS) selected = slot;
}

int Inventory::getSelectedSlot() const {return selected;}
ItemType Inventory::getSelectedType() const {return slots[selected].type;}
const ItemStack& Inventory::getSlot(int slot) const {return slots[slot];}

int Inventory::findSlot(ItemType type) const {
    for (int i = 0; i < SLOTS; i++) {
        if (slots[i].type == type) return i;
    }
    return -1;
}

const char* Inventory::itemName(ItemType type) {
    switch (type) {
        case ItemType::Pistol: return "Pistol";
        case ItemType::PizzaBox: return "Pizza";
        case ItemType::Package: return "Package";
        case ItemType::EnergyDrink: return "Energy";
        default: return ""; // No text with no item
    }
}

bool Inventory::isStackable(ItemType type) {return type != ItemType::Pistol;}
