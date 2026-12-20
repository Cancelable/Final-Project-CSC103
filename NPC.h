#ifndef NPC_H
#define NPC_H

#include <string>
#include <vector>
#include "Character.h"
#include "Path.h"

class Map;

class NPC : public Character {
    public:
        NPC(Vector3 position , Color color , std::string name , std::vector<std::string> lines , const Path *  path = nullptr);

        void update(float dt , const Map & map);

        const std::string & getName() const;
        std::string getNextLine(); // cycles through this NPC's lines
        void setTalking(bool talking); // NPCs stop walking while you talk to them

    private:
        std::string name;
        std::vector<std::string> lines;
        size_t lineIndex;

        const Path *  path;
        const Path::Node *  target; // current waypoiint
        float walkSpeed;
        bool talking;
};

#endif // NPC_H
