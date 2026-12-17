#include "TicketFile.h"

#include <cctype>
#include <fstream>
#include <iostream>

using namespace std;

const string FILE_HEADER = "Tech Support Ticket Tracker 2";
const string LEGACY_FILE_HEADER = "Tech Support Ticket Tracker 1";

bool isBlank(const string& text)
{
    for (int index = 0; index < static_cast<int>(text.size()); ++index)
    {
        if (!isspace(static_cast<unsigned char>(text[index])))
        {
            return false;
        }
    }
    return true;
}

void skipSpaces(const string& text, int& position)
{
    while (position < static_cast<int>(text.size())
           && isspace(static_cast<unsigned char>(text[position])))
    {
        ++position;
    }
}

// Reads a whole number that is at most MAX_TICKET_NUMBER.
bool readInt(const string& text, int& position, int& value)
{
    const int length = static_cast<int>(text.size());
    skipSpaces(text, position);
    if (position >= length || !isdigit(static_cast<unsigned char>(text[position])))
    {
        return false;
    }

    int result = 0;
    while (position < length && isdigit(static_cast<unsigned char>(text[position])))
    {
        result = result * 10 + (text[position] - '0');
        if (result > MAX_TICKET_NUMBER)
        {
            return false;
        }
        ++position;
    }
    value = result;
    return true;
}

// Reads "text" where \" and \\ stand for a quote and a backslash.
bool readQuoted(const string& text, int& position, string& value)
{
    const int length = static_cast<int>(text.size());
    skipSpaces(text, position);
    if (position >= length || text[position] != '"')
    {
        return false;
    }

    ++position;
    value = "";
    while (position < length && text[position] != '"')
    {
        if (text[position] == '\\')
        {
            ++position;
            if (position >= length)
            {
                return false;
            }
        }
        value += text[position];
        ++position;
    }
    if (position >= length)
    {
        return false;
    }
    ++position;
    return true;
}

void writeQuoted(ofstream& output, const string& text)
{
    output << '"';
    for (int index = 0; index < static_cast<int>(text.size()); ++index)
    {
        if (text[index] == '"' || text[index] == '\\')
        {
            output << '\\';
        }
        output << text[index];
    }
    output << '"';
}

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
    const bool legacyFormat = (line == LEGACY_FILE_HEADER);
    if (!input || (!legacyFormat && line != FILE_HEADER))
    {
        error = "Could not read a valid header from tickets.txt.";
        return false;
    }

    // Version 1 stored two extra quoted fields before the description.
    const int fieldCount = legacyFormat ? 5 : 3;
    vector<Ticket> loadedTickets;
    int lineNumber = 1;
    int lastNumber = 0;
    while (getline(input, line))
    {
        ++lineNumber;
        int position = 0;
        int number = 0;
        int problemType = 0;
        int status = 0;
        string fields[5];

        bool valid = readInt(line, position, number)
                  && readInt(line, position, problemType)
                  && readInt(line, position, status);
        for (int field = 0; valid && field < fieldCount; ++field)
        {
            valid = readQuoted(line, position, fields[field]);
        }
        if (valid)
        {
            skipSpaces(line, position);
            valid = (position == static_cast<int>(line.size()));
        }

        const string& description = fields[fieldCount - 1];
        const bool legacyFieldsMatch = !legacyFormat
            || (fields[2].empty() && fields[3].empty())
            || (!isBlank(fields[2]) && !isBlank(fields[3]));
        if (!valid || number <= lastNumber
            || problemType < 1 || problemType > static_cast<int>(ProblemType::Other)
            || status < 1 || status > static_cast<int>(Status::Resolved)
            || isBlank(fields[0]) || isBlank(fields[1]) || isBlank(description)
            || !legacyFieldsMatch)
        {
            error = "Invalid ticket on line " + to_string(lineNumber)
                  + " of tickets.txt.";
            return false;
        }

        const Customer customer(fields[0], fields[1]);
        Ticket ticket(number, customer, static_cast<ProblemType>(problemType),
                      description);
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
        output << ticket.getNumber() << ' '
               << static_cast<int>(ticket.getProblemType()) << ' '
               << static_cast<int>(ticket.getStatus()) << ' ';
        writeQuoted(output, ticket.getCustomer().getId());
        output << ' ';
        writeQuoted(output, ticket.getCustomer().getName());
        output << ' ';
        writeQuoted(output, ticket.getDescription());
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
