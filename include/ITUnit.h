#pragma once
#include "DynamicArray.h"
#include "Technician.h"
#include "Ticket.h"
#include "TicketQueue.h"
#include "UrgentRequestsQueue.h"
#include "CancellationQueue.h"

class ITUnit
{
    DynamicArray<Technician> &technicians;
    TicketQueue normalTickets;
    TicketQueue specialisedTickets;
    UrgentRequestsQueue urgentTickets;
    CancellationQueue cancellationQueue;

public:
    ITUnit(DynamicArray<Technician> &technicians);

    void queueTicket(Ticket *ticket);
    void cancelTicket(int ticketId);
    void assignTicketsToTechnicians();
};