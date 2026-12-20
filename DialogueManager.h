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

        void draw() const; // Draws the dialogue box
        const std::string& getPrompt() const; // Returns the "Press E to talk" text

    private:
        void close(); // Closes the current dialogue

        NPC *  speaker = nullptr; // Only talk to one NPC at a time
        std::string speakerName; // Name of the current speaker
        std::string currentLine; // Current dialogue text
        std::string prompt; // Text shown when near an NPC

        bool offerOpen = false; // Waiting for Y or N
        bool lastLineWasOffer = false; // Keeps track of whether the last dialogue was an offer
};

#endif // DIALOGUEMANAGER_H