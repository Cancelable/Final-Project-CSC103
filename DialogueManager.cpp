#include "DialogueManager.h"
#include "Globals.h"
#include "Map.h"
#include "NPC.h"
#include "User.h"
#include "raymath.h"

void DialogueManager::update(const User & user , Map & map) {

    if (user.getState()==PlayerState::Driving) {
        close();
        showPrompt = false;
        return;
    }

    NPC *  nearby = map.findNearestNPC(user.getPosition() , INTERACT_RANGE);
    showPrompt = (nearby != nullptr && speaker==nullptr);

    if (IsKeyPressed(KEY_E) && nearby!=nullptr) {
        if (speaker != nullptr && speaker != nearby) speaker->setTalking(false);
        speaker = nearby;
        speaker->setTalking(true);
        speakerName = speaker->getName();
        currentLine = speaker->getNextLine();
    }

    // if ur far enough get rid of the dialogue
    if ((speaker != nullptr) && (Vector3Distance(user.getPosition() , speaker->getPosition()) > INTERACT_RANGE *  2.0f)) {
        close();
    }

}

void DialogueManager::close() {
    if (speaker != nullptr) speaker->setTalking(false);
    speaker = nullptr;
}

void DialogueManager::draw() const {
    if (showPrompt) {
        const char *  text = "Press E to talk";
        DrawText(text , SCREEN_WIDTH / 2 - MeasureText(text , 24) / 2 , SCREEN_HEIGHT - 160 , 24 , WHITE);
    }
    if (speaker!=nullptr) {
        DrawRectangle(40 , SCREEN_HEIGHT - 150 , SCREEN_WIDTH - 80 , 100 , Fade(BLACK , 0.75f));
        DrawText(speakerName.c_str() , 60 , SCREEN_HEIGHT - 120 , 24 , YELLOW);
        DrawText(currentLine.c_str() , 60 , SCREEN_HEIGHT - 85 , 22 , WHITE);
        DrawText("[E] next line (walk away to leave)" , 60 , SCREEN_HEIGHT - 55 , 16 , LIGHTGRAY);
    }
}
