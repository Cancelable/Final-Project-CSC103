#include "DialogueManager.h"
#include "Globals.h"
#include "JobManager.h"
#include "Map.h"
#include "NPC.h"
#include "User.h"
#include "raymath.h"

bool DialogueManager::update(User& user, Map& map, JobManager& jobs, bool interactPressed) {
    prompt.clear();
    if (user.getState()==PlayerState::Driving) {
        close();
        return false;
    }

    // if ur far enough get rid of the dialogue
    // Y accepts, N declines
    if (speaker != nullptr && offerOpen) {
        if (IsKeyPressed(KEY_Y)) {
            currentLine = jobs.acceptOffer(speaker->getOffer(), user, map);
            offerOpen = false;
        } else if (IsKeyPressed(KEY_N)) {
            currentLine = "Alright, maybe next time.";
            offerOpen = false;
        }
    }

    NPC *  nearby = map.findNearestNPC(user.getPosition() , INTERACT_RANGE);
    bool usedPress = false;

    if (interactPressed && nearby != nullptr) {
        bool sameSpeaker = (speaker == nearby);
        if (speaker != nullptr && !sameSpeaker) speaker->setTalking(false);
        speaker = nearby;
        speaker->setTalking(true);
        speakerName = speaker->getName();

        // Pitch the offer first
        // E again for small talk
        if (speaker->hasOffer() && !(sameSpeaker && lastLineWasOffer)) {
            currentLine = speaker->getOfferPitch();
            offerOpen = true;
            lastLineWasOffer = true;
        } else {
            currentLine = speaker->getNextLine();
            offerOpen = false;
            lastLineWasOffer = false;
        }
        usedPress = true;
    }

    // Show the 2d prompt when someone is closeby
    if (nearby != nullptr && speaker == nullptr) prompt = "Press E to talk to " + nearby->getName();

    if ((speaker != nullptr) && (Vector3Distance(user.getPosition() , speaker->getPosition()) > INTERACT_RANGE *  2.0f)) {
        close();
    }
    return usedPress;
}

void DialogueManager::close() {
    if (speaker != nullptr) speaker->setTalking(false);
    speaker = nullptr;
    offerOpen = false;
    lastLineWasOffer = false;
}

const std::string& DialogueManager::getPrompt() const {
    return prompt;
}

void DialogueManager::draw() const {
    if (speaker == nullptr) return;
    int top = SCREEN_HEIGHT - 245;
    DrawRectangle(40, top, SCREEN_WIDTH - 80, 105, Fade(BLACK, 0.75f));
    DrawText(speakerName.c_str(), 60, top + 10, 24, YELLOW);
    DrawText(currentLine.c_str(), 60, top + 44, 22, WHITE);
    // Different hint while an offer is open
    const char* hint = offerOpen ? "[Y] Accept    [N] No thanks    [E] chat"
                                 : "[E] keep talking   (walk away to leave)";
    DrawText(hint, 60, top + 78, 18, offerOpen ? GOLD : LIGHTGRAY);
}
