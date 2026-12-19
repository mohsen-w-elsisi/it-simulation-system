#ifndef URGENTREQUESTSQUEUE_H
#define URGENTREQUESTSQUEUE_H
#include "PriorityQueue.h"
#include "Ticket.h"

class UrgentRequestsQueue : public PriorityQueue<Ticket *>
{
private:
    bool comesBefore(Ticket* a, Ticket* b) const {
        if (a->urgencyLevel != b->urgencyLevel)
            return a->urgencyLevel > b->urgencyLevel;
        if (a->requestTime != b->requestTime)
            return a->requestTime < b->requestTime;
        return a->id < b->id;
    }

public:
   bool enqueue(Ticket* t) {
        Node<Ticket*>* n = new Node<Ticket*>(t, t->urgencyLevel);

        if (front == NULL || comesBefore(t, front->data)) {
            n->next = front;
            front = n;
            if (rear == NULL)
                rear = n;
        } else {
            Node<Ticket*>* cur = front;
            while (cur->next != NULL && !comesBefore(t, cur->next->data))
                cur = cur->next;
            n->next = cur->next;
            cur->next = n;
            if (n->next == NULL)
                rear = n;
        }
        count++;
        return true;
    }

    bool removeByID(int id)
    {
        Node<Ticket *> *cur = front;
        while (cur != NULL)
        {
            if (cur->data->id == id)
                return remove(cur->data);
            cur = cur->next;
        }
        return false;
    }

    void print() const
    {
        Node<Ticket *> *cur = front;
        while (cur != NULL)
        {
            cout << cur->data->id;
            if (cur->next != NULL)
                cout << ", ";
            cur = cur->next;
        }
    }
};

#endif
