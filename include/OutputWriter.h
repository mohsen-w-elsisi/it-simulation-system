#pragma once
#include <fstream>
#include <iomanip>
#include "DynamicArray.h"
#include "LinkedList.h"
#include "Ticket.h"
#include "Technician.h"

class OutputWriter
{
public:
    static bool write(const char *fileName,
                      const DynamicArray<Ticket> &tickets,
                      const LinkedList<const Ticket *> &completed,
                      const LinkedList<const Ticket *> &cancelled,
                      const DynamicArray<Technician> &technicians,
                      int locationCount,
                      int finalMinute)
    {
        std::ofstream out(fileName);
        if (!out.is_open())
            return false;

        int req[3] = {0, 0, 0}, done[3] = {0, 0, 0};
        for (int i = 0; i < tickets.length(); i++)
            req[index(tickets[i].type)]++;

        int stCount = 0, gtCount = 0;
        for (int i = 0; i < technicians.length(); i++)
        {
            if (technicians[i].getType() == Technician::Type::SPECIALISED)
                stCount++;
            else
                gtCount++;
        }
        int techCount = technicians.length();

        DynamicArray<int> busy;
        for (int i = 0; i < techCount; i++)
            busy.pushBack(0);

        out << "FT RID QT WT ST AT TID LID\n";
        long sumWT = 0, sumRes = 0;
        for (int i = 0; i < completed.length(); i++)
        {
            const Ticket *t = completed[i];
            int wt = t->startTime - t->requestTime;
            out << t->endTime << ' ' << t->id << ' ' << t->requestTime << ' ' << wt << ' '
                << t->startTime << ' ' << t->assignmentTime << ' ' << t->technicianId << ' '
                << t->locationId + 1 << '\n';
            sumWT += wt;
            sumRes += t->endTime - t->requestTime;
            done[index(t->type)]++;
            addBusy(technicians, busy, t);
        }
        for (int i = 0; i < cancelled.length(); i++)
            addBusy(technicians, busy, cancelled[i]);

        int nDone = completed.length();
        long totalBusy = 0;
        for (int i = 0; i < techCount; i++)
            totalBusy += busy[i];

        double avgWT = nDone ? (double)sumWT / nDone : 0.0;
        double avgRes = nDone ? (double)sumRes / nDone : 0.0;
        double avgBusy = techCount ? (double)totalBusy / techCount : 0.0;
        double util = (techCount && finalMinute > 0) ? 100.0 * totalBusy / ((double)techCount * finalMinute) : 0.0;

        out << "\nRequests: " << tickets.length() << " [NR: " << req[0] << ", SR: " << req[1] << ", UR: " << req[2] << "]\n";
        out << "Completed: " << nDone << " [NR: " << done[0] << ", SR: " << done[1] << ", UR: " << done[2] << "]\n";
        out << "Cancelled: " << cancelled.length() << "\n";
        out << "Locations: " << locationCount << "\n";
        out << "Technicians: " << techCount << " [Specialist: " << stCount << ", General: " << gtCount << "]\n";
        out << std::fixed << std::setprecision(2);
        out << "Average waiting time: " << avgWT << "\n";
        out << "Average resolution time: " << avgRes << "\n";
        out << "Average busy time: " << avgBusy << "\n";
        out << "Simulation time: " << finalMinute << "\n";
        out << "Average utilisation: " << util << "%\n";

        out << "Individual busy times: ";
        for (int i = 0; i < techCount; i++)
        {
            if (i > 0)
                out << "; ";
            out << "technician " << technicians[i].getId() << " = " << busy[i];
        }
        if (techCount == 0)
            out << "none";
        out << ". Total = " << totalBusy << " minutes.\n";

                out << "\nTicket counts by location:\n";
        for (int l = 0; l < locationCount; l++)
        {
            int n = 0;
            for (int i = 0; i < tickets.length(); i++)
                if (tickets[i].locationId == l)
                    n++;
            out << "Location " << (l + 1) << ": " << n << "\n";
        }
        out.close();
        return true;
    }

private:
    static int index(Ticket::Type type)
    {
        if (type == Ticket::Type::NORMAL)
            return 0;
        if (type == Ticket::Type::SPECIALISED)
            return 1;
        return 2;
    }

    static void addBusy(const DynamicArray<Technician> &techs, DynamicArray<int> &busy, const Ticket *t)
    {
        if (t->technicianId < 0)
            return;
        for (int j = 0; j < techs.length(); j++)
            if (techs[j].getId() == t->technicianId)
            {
                busy[j] += t->endTime - t->startTime;
                return;
            }
    }
};
