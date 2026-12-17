#include "TicketFile.h"

#include <cctype>
#include <fstream>
#include <iostream>

using namespace std;

const string FILE_HEADER = "Tech Support Ticket Tracker 2";

// Each line is: number problemType status "customer ID" "customer name" "description"
// Inside the quotes, \" stands for a quote and \\ for a backslash.
bool loadTickets(const string& fileName, vector<Ticket>& tickets, string& error)
{
    ifstream input(fileName.c_str());
    if (!input)
    {
        // No file yet means a new, empty tracker.
        tickets.clear();
        return true;
    }

    string line;
    getline(input, line);
    if (!line.empty() && line[line.size() - 1] == '\r')
    {
        line.erase(line.size() - 1);
    }
    if (!input || line != FILE_HEADER)
    {
        error = "Could not read a valid header from tickets.txt.";
        return false;
    }

    vector<Ticket> loadedTickets;
    int lineNumber = 1;
    int lastNumber = 0;
    while (getline(input, line))
    {
        ++lineNumber;
        const int length = static_cast<int>(line.size());
        int position = 0;
        int numbers[3] = {0, 0, 0};
        string fields[3];
        bool valid = true;

        // Fields 0-2 are whole numbers, fields 3-5 are quoted text.
        for (int field = 0; valid && field < 6; ++field)
        {
            while (position < length && isspace(static_cast<unsigned char>(line[position])))
            {
                ++position;
            }

            if (field < 3)
            {
                int digits = 0;
                while (position < length && isdigit(static_cast<unsigned char>(line[position]))
                       && numbers[field] <= MAX_TICKET_NUMBER)
                {
                    numbers[field] = numbers[field] * 10 + (line[position] - '0');
                    ++digits;
                    ++position;
                }
                valid = digits > 0 && numbers[field] <= MAX_TICKET_NUMBER;
            }
            else
            {
                valid = position < length && line[position] == '"';
                ++position;
                while (valid && position < length && line[position] != '"')
                {
                    if (line[position] == '\\')
                    {
                        ++position;
                    }
                    if (position < length)
                    {
                        fields[field - 3] += line[position];
                        ++position;
                    }
                    else
                    {
                        valid = false;
                    }
                }
                valid = valid && position < length;   // needs a closing quote
                ++position;
            }
        }
        while (position < length && isspace(static_cast<unsigned char>(line[position])))
        {
            ++position;
        }

        // The customer ID is saved in quotes but must be a whole number from 1 up.
        int customerId = 0;
        bool idValid = !fields[0].empty();
        for (int index = 0; index < static_cast<int>(fields[0].size()); ++index)
        {
            if (!isdigit(static_cast<unsigned char>(fields[0][index])))
            {
                idValid = false;
            }
            else if (customerId <= MAX_CUSTOMER_ID)
            {
                customerId = customerId * 10 + (fields[0][index] - '0');
            }
        }
        idValid = idValid && customerId >= 1 && customerId <= MAX_CUSTOMER_ID;

        // The name and description need at least one character that is not a space.
        bool blankField = false;
        for (int field = 1; field < 3; ++field)
        {
            bool hasText = false;
            for (int index = 0; index < static_cast<int>(fields[field].size()); ++index)
            {
                if (!isspace(static_cast<unsigned char>(fields[field][index])))
                {
                    hasText = true;
                }
            }
            if (!hasText)
            {
                blankField = true;
            }
        }

        const int number = numbers[0];
        const int problemType = numbers[1];
        const int status = numbers[2];
        if (!valid || position != length || number <= lastNumber
            || problemType < 1 || problemType > static_cast<int>(ProblemType::Other)
            || status < 1 || status > static_cast<int>(Status::Resolved)
            || !idValid || blankField)
        {
            error = "Invalid ticket on line " + to_string(lineNumber)
                  + " of tickets.txt.";
            return false;
        }

        const Customer customer(customerId, fields[1]);
        Ticket ticket(number, customer, static_cast<ProblemType>(problemType),
                      fields[2]);
        ticket.setStatus(static_cast<Status>(status));
        loadedTickets.push_back(ticket);
        lastNumber = number;
    }
    if (input.bad())
    {
        error = "Could not finish reading tickets.txt.";
        return false;
    }

    tickets = loadedTickets;
    return true;
}

bool saveTickets(const string& fileName, const vector<Ticket>& tickets)
{
    ofstream output(fileName.c_str());
    if (!output)
    {
        cout << "Save failed. Could not open tickets.txt for writing. "
             << "No changes were made.\n";
        return false;
    }

    output << FILE_HEADER << '\n';
    for (const Ticket& ticket : tickets)
    {
        const string text[3] = {to_string(ticket.getCustomer().getId()),
                                ticket.getCustomer().getName(),
                                ticket.getDescription()};
        output << ticket.getNumber() << ' '
               << static_cast<int>(ticket.getProblemType()) << ' '
               << static_cast<int>(ticket.getStatus());
        for (int field = 0; field < 3; ++field)
        {
            output << " \"";
            for (int index = 0; index < static_cast<int>(text[field].size()); ++index)
            {
                if (text[field][index] == '"' || text[field][index] == '\\')
                {
                    output << '\\';
                }
                output << text[field][index];
            }
            output << '"';
        }
        output << '\n';
    }
    output.close();

    if (!output)
    {
        cout << "Save failed. Could not finish writing tickets.txt. "
             << "Check the file before closing the program.\n";
        return false;
    }
    return true;
}
