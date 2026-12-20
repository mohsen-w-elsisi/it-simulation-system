#include "ITUnit.h"
#include "Ticket.h"

ITUnit::ITUnit(DynamicArray<Technician> &technicians, const DynamicArray<ProblemType> &problems)
    : technicians(technicians), problems(problems)
{
}

void ITUnit::queueTicket(Ticket *ticket)
{
    if (!ticket) {return;}
    if (ticket->type == Ticket::Type::NORMAL)
        normalTickets.enqueue(ticket);
    else if (ticket->type == Ticket::Type::SPECIALISED)
        specialisedTickets.enqueue(ticket);
    else if (ticket->type == Ticket::Type::URGENT)
        urgentTickets.enqueue(ticket);
}

void ITUnit::loadCancellations(DynamicArray<Cancellation> &cancellations){
    for (int i = 0; i < cancellations.length(); ++i){
        cancellationQueue.enqueue(&cancellations[i]);
    }
}

void ITUnit::cancelTicket(int ticketId)
{
    if (normalTickets.removeByID(ticketId))
        return;
}

Ticket* ITUnit::findTicketById(int ticketId) const{
    for (int i = 0; i < normalTickets.getCount(); i++){
        Ticket* x = nullptr;
        normalTickets.getAt(i,x);
        if (x != nullptr && x->id == ticketId){return x;}
    }
    return nullptr;
}

void ITUnit::processCancellations(int currentTime, LinkedList<const Ticket *> &cancelledTickets){
    while(!cancellationQueue.isEmpty()){
        Cancellation* ticketToCancel = nullptr;
        if(!cancellationQueue.peek(ticketToCancel) || !ticketToCancel) {return;}
        if (ticketToCancel->cancellationTime > currentTime){break;}

        Ticket* x = findTicketById(ticketToCancel->ticketId);
        if (x && normalTickets.containsTicket(ticketToCancel->ticketId)){
            if (x->type == Ticket::Type::NORMAL){
                cancellationQueue.dequeue(ticketToCancel);
                cancelledTickets.pushBack(x);
                normalTickets.removeByID(ticketToCancel->ticketId);
                continue;
            }
            else {cancellationQueue.dequeue(ticketToCancel); continue;}
        }

        else {
            bool foundTicketTechnician = false;
            for (int i = 0; i < technicians.length(); i++){
                const Ticket *curr = technicians[i].getCurrentAssignment();
                if (technicians[i].isAssigned() && curr && curr->type == Ticket::Type::NORMAL && curr->id == ticketToCancel->ticketId){
                    auto temp = technicians[i].finishAssignment();
                    const_cast<Ticket *>(temp)->endTime = currentTime;
                    cancelledTickets.pushBack(temp);
                    cancellationQueue.dequeue(ticketToCancel);
                    foundTicketTechnician = true;
                    break;
                }
            }
            if (!foundTicketTechnician){
                cancellationQueue.dequeue(ticketToCancel);
                continue;
            }
        }
    }
}
        
Technician* ITUnit::findEmptyTech(Technician::Type type){
    Technician* bestFit = nullptr;
    for (int i = 0; i < technicians.length(); i++){
        if (!technicians[i].isAssigned() && technicians[i].getType() == type){
            if (bestFit == nullptr || technicians[i].getId() < bestFit ->getId()){
                bestFit = &technicians[i];
            }
        }
    }
    return bestFit;
}

void ITUnit::assignTicketsToTechnicians(int currentTime)
{
    while (!urgentTickets.isEmpty()){
        Technician* tech = findEmptyTech(Technician::Type::GENERAL);
        if (!tech)
            tech = findEmptyTech(Technician::Type::SPECIALISED);
        if (!tech)
            break;
        
        Ticket* t = nullptr;
        if(!urgentTickets.dequeue(t) || !t) continue;
        tech->assign(t);
        t->assignmentTime = currentTime;
        t->startTime = currentTime;
        t->technicianId = tech->getId();
        t->endTime = currentTime + t->duration(problems);
    }
    
    while (!specialisedTickets.isEmpty()){
        Technician* tech = findEmptyTech(Technician::Type::SPECIALISED);
        if (tech){
            Ticket* t = nullptr;
            if(!specialisedTickets.dequeue(t) || !t) continue;
            tech->assign(t);
            t->assignmentTime = currentTime;
            t->startTime = currentTime;
            t->technicianId = tech->getId();
            t->endTime = currentTime + t->duration(problems);
        }
        else break;
    }

    while (!normalTickets.isEmpty()){
        Technician* tech = findEmptyTech(Technician::Type::GENERAL);
        if (tech){
            Ticket* t = nullptr;
            if(!normalTickets.dequeue(t) || !t) continue;
            tech->assign(t);
            t->assignmentTime = currentTime;
            t->startTime = currentTime;
            t->technicianId = tech->getId();
            t->endTime = currentTime + t->duration(problems);
        }
        else break;         
    }
}

void ITUnit::finishTickets(int currentTime, LinkedList<const Ticket *> &completedTickets){
    for (int i = 0; i < technicians.length(); i++){
        if (technicians[i].isAssigned()){
            if (technicians[i].getCurrentAssignment()->endTime == currentTime){
                completedTickets.pushBack(technicians[i].getCurrentAssignment());
                technicians[i].finishAssignment();
            }
        }
    }
}

bool ITUnit::hasNoWork() const{
    bool assignedTechnician = true;
    for (int i = 0; i < technicians.length(); i++){
        if(technicians[i].isAssigned()){
            assignedTechnician = false;
            break;
        }
    }
    return urgentTickets.isEmpty() && specialisedTickets.isEmpty() && normalTickets.isEmpty() && cancellationQueue.isEmpty() && assignedTechnician;
}

DynamicArray<Ticket *> ITUnit::getWaitingTickets() const
{
    DynamicArray<Ticket *> waiting;
    Ticket *t = nullptr;
    for (int i = 0; i < urgentTickets.getCount(); i++)
        if (urgentTickets.getAt(i, t))
            waiting.pushBack(t);
    for (int i = 0; i < specialisedTickets.getCount(); i++)
        if (specialisedTickets.getAt(i, t))
            waiting.pushBack(t);
    for (int i = 0; i < normalTickets.getCount(); i++)
        if (normalTickets.getAt(i, t))
            waiting.pushBack(t);
    return waiting;
}