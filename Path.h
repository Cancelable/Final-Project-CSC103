#ifndef PATH_H
#define PATH_H

#include "raylib.h"

class Path {
    public:
        struct Node {
            Vector3 point;
            Node *  next;
        };

        Path();
        ~Path(); // clean up

        Path(const Path &) = delete;
        Path & operator=(const Path &) = delete;

        void addPoint(Vector3 point);
        const Node *  getStart() const;
        const Node* getNode(int index) const; // Walks index steps from the start
        bool isEmpty() const;

    private:
        Node *  head;
        Node *  tail;
};

#endif // PATH_H
