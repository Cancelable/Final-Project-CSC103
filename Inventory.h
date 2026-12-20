#ifndef INVENTORY_H
#define INVENTORY_H

// All item kinds
enum class ItemType { None, Pistol, PizzaBox, Package, EnergyDrink };

// One slot
struct ItemStack {
    ItemType type = ItemType::None;
    int count = 0;
};

// Stacking is for everything except the pistol
class Inventory {
public:
    static const int SLOTS = 5;

    bool add(ItemType type, int amount); // False if full
    bool remove(ItemType type, int amount); // False if not enough
    int count(ItemType type) const;

    void select(int slot);
    int getSelectedSlot() const;
    ItemType getSelectedType() const;
    const ItemStack& getSlot(int slot) const;
    int findSlot(ItemType type) const; // -1 if missing

    static const char* itemName(ItemType type);
    static bool isStackable(ItemType type);

private:
    ItemStack slots[SLOTS];
    int selected = 0;
};

#endif // INVENTORY_H
