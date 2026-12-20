#pragma once
#include "DynamicArray.h"
#include "Technician.h"
#include "Ticket.h"
#include "TicketQueue.h"
#include "LinkedList.h"
#include "UrgentRequestsQueue.h"
#include "CancellationQueue.h"

class ITUnit
{
    DynamicArray<Technician> &technicians;
    const DynamicArray<ProblemType> &problems;
    TicketQueue normalTickets;
    TicketQueue specialisedTickets;
    UrgentRequestsQueue urgentTickets;
    CancellationQueue cancellationQueue;
    Ticket *findTicketById(int ticketId) const;
    Technician* findEmptyTech(Technician::Type type);

public:
    ITUnit(DynamicArray<Technician> &technicians, const DynamicArray<ProblemType> &problems);
    void queueTicket(Ticket *ticket);
    void loadCancellations(DynamicArray<Cancellation> &cancellations);
    void cancelTicket(int ticketId);
    void processCancellations(int currentTime, LinkedList<const Ticket *> &cancelledTickets);
    void assignTicketsToTechnicians(int currentTime);
    void finishTickets(int currentTime, LinkedList<const Ticket *> &completedTickets);
    bool hasNoWork() const;
    DynamicArray<Ticket *> getWaitingTickets() const;
};