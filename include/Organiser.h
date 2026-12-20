#pragma once
#include "DynamicArray.h"
#include "Ticket.h"
#include "Technician.h"
#include "ITUnit.h"
#include "UserInterface.h"
#include "LinkedList.h"

class Organiser
{
    DynamicArray<Technician> technicians;
    DynamicArray<Ticket> tickets;
    DynamicArray<Cancellation> cancellations;
    DynamicArray<string> locations;
    DynamicArray<ProblemType> problems;

    LinkedList<const Ticket *> completedTickets;
    LinkedList<const Ticket *> cancelledTickets;

    ITUnit itUnit;
    UserInterface ui;

    int requestIndex = 0;
    int currentTIme = 0;

public:
    Organiser();

    void initialise();
    void run();
    void sortCompletedTickets(LinkedList<const Ticket *> &completedTickets);
    void runTest();

private:
    void updateITUnit();
};