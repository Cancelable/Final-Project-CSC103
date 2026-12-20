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

    // Check if there is an active speaker and an open offer
    if (speaker != nullptr && offerOpen) {

        // Press Y to accept the offer
        if (IsKeyPressed(KEY_Y)) {
            currentLine = jobs.acceptOffer(speaker->getOffer(), user, map);
            offerOpen = false; // Close the offer

        // Press N to decline the offer
        } else if (IsKeyPressed(KEY_N)) {
            currentLine = "Alright, maybe next time.";
            offerOpen = false; // Close the offer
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

        // Show the offer first if available
        if (speaker->hasOffer() && !(sameSpeaker && lastLineWasOffer)) {
            currentLine = speaker->getOfferPitch();
            offerOpen = true;
            lastLineWasOffer = true;
        } else {
            // Press E again for regular dialogue
            currentLine = speaker->getNextLine();
            offerOpen = false;
            lastLineWasOffer = false;
        }
        usedPress = true; // Mark the key press as used
    }

    // Show the 2D prompt when an NPC is nearby and no dialogue is active
    if (nearby != nullptr && speaker == nullptr)
        prompt = "Press E to talk to " + nearby->getName();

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
      // Do not draw dialogue if no one is speaking
    if (speaker == nullptr) return;

    // Set the position and draw the dialogue box
    int top = SCREEN_HEIGHT - 245;
    DrawRectangle(40, top, SCREEN_WIDTH - 80, 105, Fade(BLACK, 0.75f));

    // Display the speaker's name and dialogue
    DrawText(speakerName.c_str(), 60, top + 10, 24, YELLOW);
    DrawText(currentLine.c_str(), 60, top + 44, 22, WHITE);

    // Change the controls depending on whether an offer is open
    const char* hint = offerOpen ? "[Y] Accept    [N] No thanks    [E] chat"
                                 : "[E] keep talking   (walk away to leave)";

    // Display the controls at the bottom of the dialogue box
    DrawText(hint, 60, top + 78, 18, offerOpen ? GOLD : LIGHTGRAY);
}