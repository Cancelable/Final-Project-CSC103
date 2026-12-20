#ifndef DIALOGUEMANAGER_H
#define DIALOGUEMANAGER_H

#include <string>

class NPC;
class User;
class Map;

class DialogueManager {
    public:
        void update(const User & user , Map & map);
        void draw() const;

    private:
        void close();

        NPC *  speaker = nullptr; // u only talk to one at once
        std::string speakerName;
        std::string currentLine;
        bool showPrompt = false;
};

#endif // DIALOGUEMANAGER_H
