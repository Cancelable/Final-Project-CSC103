#include "Path.h"

Path::Path() : head(nullptr) , tail(nullptr) {}

// clean up
Path::~Path() {
    if (head==nullptr) return;
    Node *  current = head->next;
    while (current != head) {
        Node *  nextNode = current->next;
        delete current;
        current = nextNode;
    }
    delete head; // clean waypoint now that its useless
}

void Path::addPoint(Vector3 point) {
    Node *  node = new Node{ point , nullptr };
    if (head==nullptr) {
        head = node;
        tail = node;
        node->next = node;
    }
    else {
        tail->next = node;
        node->next = head;
        tail = node;
    }
}

const Path::Node *  Path::getStart() const {
    return head;
}

// Go through the linked list to find a node
const Path::Node* Path::getNode(int index) const {
    const Node* node = head;

    // Move to the requested index
    for (int i = 0; i < index && node != nullptr; i++) node = node->next;

    return node;
}
bool Path::isEmpty() const {
    return (head==nullptr);
}
