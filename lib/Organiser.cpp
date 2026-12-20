#include <random>
#include <string>
#include "Organiser.h"
#include "ConfigLoader.h"
#include "Ticket.h"
#include "ITUnit.h"
#include "Queue.h"
#include "CancellationQueue.h"
#include "OutputWriter.h"
using namespace std;

Organiser::Organiser() : itUnit(technicians, problems) {}

void Organiser::initialise()
{
    string configFileName = ui.askConfigFileName();
    AppConfig config = ConfigLoader(configFileName).load();

    for (int i = 1; i <= config.stCount; i++)
        technicians.pushBack(Technician(i, Technician::Type::SPECIALISED));
    for (int i = config.stCount + 1; i <= config.stCount + config.gtCount; i++)
        technicians.pushBack(Technician(i, Technician::Type::GENERAL));

    locations = std::move(config.locations);
    problems = std::move(config.problems);
    tickets = std::move(config.tickets);
    cancellations = std::move(config.cancellations);

    itUnit.loadCancellations(cancellations);
    ui.askOutputMode();

    srand(time(NULL));
}

void Organiser::run()
{
    int currentTIme = 1;
    DynamicArray<Ticket *> emptyArray;

    if (tickets.length() == 0 && itUnit.hasNoWork()) {
        itUnit.finishTickets(currentTIme, completedTickets);
        itUnit.processCancellations(currentTIme, cancelledTickets);
        itUnit.assignTicketsToTechnicians(currentTIme);
        DynamicArray<Ticket *> waiting = itUnit.getWaitingTickets();
        ui.displaySystemStatus({
            .currentTime = currentTIme,
            .schedualedTickets = &emptyArray,
            .completedTickets = &completedTickets,
            .cancelledTickets = &cancelledTickets,
            .technicians = &technicians,
            .problems = &problems,
            .locations = &locations,
        });
        OutputWriter::write("output.txt", tickets, completedTickets, cancelledTickets,
                    technicians, locations.length(), 1);
        return;
    }

    while (!(requestIndex >= tickets.length() && itUnit.hasNoWork())){
        itUnit.finishTickets(currentTIme, completedTickets);
        sortCompletedTickets(completedTickets);
        while(requestIndex < tickets.length() && tickets[requestIndex].requestTime == currentTIme){
            itUnit.queueTicket(&tickets[requestIndex]);
            requestIndex++;
        }
        itUnit.processCancellations(currentTIme, cancelledTickets);
        itUnit.assignTicketsToTechnicians(currentTIme);
        DynamicArray<Ticket *> waiting = itUnit.getWaitingTickets();
        ui.displaySystemStatus({
            .currentTime = currentTIme,
            .schedualedTickets = &waiting,
            .completedTickets = &completedTickets,
            .cancelledTickets = &cancelledTickets,
            .technicians = &technicians,
            .problems = &problems,
            .locations = &locations,
        });

        if (requestIndex >= tickets.length() && itUnit.hasNoWork()){break;}
        currentTIme++;
    }

    sortCompletedTickets(completedTickets);
    OutputWriter::write("output.txt", tickets, completedTickets, cancelledTickets,
                    technicians, locations.length(), currentTIme);
}

void Organiser::sortCompletedTickets(LinkedList<const Ticket *> &completedTickets){
    int size = completedTickets.length();
    if (size < 2){return;}
    bool sorted = true;
    while (sorted){
        sorted = false;
        for (int i = 0; i < size - 1; i++){
            const Ticket* x = completedTickets[i];
            const Ticket* y = completedTickets[i+1];
            if (x && y && (x->endTime > y->endTime || (x->endTime == y->endTime && x->id > y->id))){
                completedTickets[i] = y;
                completedTickets[i+1] = x;
                sorted = true;
            }
        }
    }
}
void Organiser::runTest()
{
    int num = rand() % 100 + 1;

    if (num >= 10 && num < 20)
    {
        for (int i = 0; i < tickets.length(); i++)
        {
            if (tickets[i].type == Ticket::Type::URGENT)
            {
                if (completedTickets.contains(&tickets[i]) || cancelledTickets.contains(&tickets[i]))
                {
                    continue;
                }
                completedTickets.pushBack(&tickets[i]);
                break;
            }
        }
    }
    else if (num >= 20 && num < 30)
    {
        for (int i = 0; i < tickets.length(); i++)
        {
            if (tickets[i].type == Ticket::Type::SPECIALISED)
            {
                if (completedTickets.contains(&tickets[i]) || cancelledTickets.contains(&tickets[i]))
                {
                    continue;
                }
                completedTickets.pushBack(&tickets[i]);
                break;
            }
        }
    }

    else if (num >= 30 && num < 45)
    {
        for (int i = 0; i < tickets.length(); i++)
        {
            if (tickets[i].type == Ticket::Type::NORMAL)
            {
                if (completedTickets.contains(&tickets[i]) || cancelledTickets.contains(&tickets[i]))
                {
                    continue;
                }
                completedTickets.pushBack(&tickets[i]);
                break;
            }
        }
    }

    else if (num >= 45 && num < 50)
    {
        for (int i = 0; i < tickets.length(); i++)
        {
            if (tickets[i].type == Ticket::Type::NORMAL && !completedTickets.contains(&tickets[i]))
            {
                if (cancelledTickets.contains(&tickets[i]))
                {
                    continue;
                }
                cancelledTickets.pushBack(&tickets[i]);
                break;
            }
        }
    }

    else if (num >= 50 && num < 60)
    {
        for (int i = 0; i < technicians.length(); i++)
        {
            if (technicians[i].getType() == Technician::Type::SPECIALISED && !technicians[i].isAssigned())
            {
                technicians[i].assign(&tickets[0]); // to assign the first ticket?? yes!
                break;
            }
        }
    }

    else if (num >= 60 && num < 70)
    {
        for (int i = 0; i < technicians.length(); i++)
        {
            if (technicians[i].getType() == Technician::Type::GENERAL && !technicians[i].isAssigned())
            {
                technicians[i].assign(&tickets[0]);
            }
            break;
        }
    }

    else if (num >= 70 && num < 85)
    {
        for (int i = 0; i < technicians.length(); i++)
        {
            if (technicians[i].isAssigned())
            {
                technicians[i].finishAssignment();
                break;
            }
        }
    }
}
