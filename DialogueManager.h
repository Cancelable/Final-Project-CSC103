#ifndef DIALOGUEMANAGER_H
#define DIALOGUEMANAGER_H

#include <string>

class NPC;
class User;
class Map;
class JobManager;

class DialogueManager {
    public:
        // Returns true if talking used the E press
        bool update(User& user, Map& map, JobManager& jobs, bool interactPressed);
        void draw() const;
        const std::string& getPrompt() const; // "Press E to talk" text

    private:
        void close();

        NPC *  speaker = nullptr; // u only talk to one at once
        std::string speakerName;
        std::string currentLine;
        std::string prompt;
        bool offerOpen = false; // Waiting for Y or N
        bool lastLineWasOffer = false;
};

#endif // DIALOGUEMANAGER_H
