#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
#include "TicketFile.h"

using namespace std;

const string FILE_NAME = "tickets.txt";
const int NUMBER_WIDTH = 11;
const int STATUS_WIDTH = 11;
const int PROBLEM_WIDTH = 14;
const int CUSTOMER_WIDTH = 27;
const int CONSOLE_WIDTH = NUMBER_WIDTH + STATUS_WIDTH + PROBLEM_WIDTH
                        + CUSTOMER_WIDTH + 13;
const int DETAIL_LABEL_WIDTH = 17;

// Returns false if the input ends before a valid number is entered.
bool readNumber(const string& prompt, int minimum, int maximum, int& value)
{
    string line;
    cout << prompt;
    while (getline(cin, line))
    {
        const int length = static_cast<int>(line.size());
        int position = 0;
        int digits = 0;
        int result = 0;
        while (position < length && isspace(static_cast<unsigned char>(line[position])))
        {
            ++position;
        }
        while (position < length && isdigit(static_cast<unsigned char>(line[position]))
               && result <= maximum)
        {
            result = result * 10 + (line[position] - '0');
            ++digits;
            ++position;
        }
        while (position < length && isspace(static_cast<unsigned char>(line[position])))
        {
            ++position;
        }

        if (digits > 0 && position == length && result >= minimum && result <= maximum)
        {
            value = result;
            return true;
        }
        cout << "Enter a whole number from " << minimum << " to "
             << maximum << ".\n" << prompt;
    }
    return false;
}

void createTicket(vector<Ticket>& tickets)
{
    if (!tickets.empty() && tickets.back().getNumber() == MAX_TICKET_NUMBER)
    {
        cout << "No more ticket numbers are available.\n";
        return;
    }

    int customerId;
    if (!readNumber("Customer ID: ", 1, MAX_CUSTOMER_ID, customerId))
    {
        return;
    }

    const string prompts[2] = {"Customer name: ", "Description: "};
    string answers[2];
    for (int index = 0; index < 2; ++index)
    {
        while (answers[index].empty())
        {
            cout << prompts[index];
            string answer;
            if (!getline(cin, answer))
            {
                return;
            }

            // Keep the text between the first and last non-space characters.
            int first = 0;
            int last = static_cast<int>(answer.size());
            while (first < last && isspace(static_cast<unsigned char>(answer[first])))
            {
                ++first;
            }
            while (last > first && isspace(static_cast<unsigned char>(answer[last - 1])))
            {
                --last;
            }
            answers[index] = answer.substr(first, last - first);
            if (answers[index].empty())
            {
                cout << "This field is required.\n";
            }
        }
    }

    const int lastProblem = static_cast<int>(ProblemType::Other);
    for (int choice = 1; choice <= lastProblem; ++choice)
    {
        cout << choice << ". " << PROBLEM_NAMES[choice - 1] << '\n';
    }
    int problemType;
    if (!readNumber("Problem type: ", 1, lastProblem, problemType))
    {
        return;
    }

    const int number = tickets.empty() ? 1 : tickets.back().getNumber() + 1;
    const Customer customer(customerId, answers[0]);
    vector<Ticket> updatedTickets = tickets;
    updatedTickets.push_back(Ticket(number, customer,
                                    static_cast<ProblemType>(problemType),
                                    answers[1]));
    if (saveTickets(FILE_NAME, updatedTickets))
    {
        tickets = updatedTickets;
        cout << "Created ticket #" << number << ".\n";
    }
}

void viewOrUpdateTicket(vector<Ticket>& tickets)
{
    int number;
    if (!readNumber("Ticket number: ", 1, MAX_TICKET_NUMBER, number))
    {
        return;
    }

    unsigned int index = 0;
    while (index < tickets.size() && tickets[index].getNumber() != number)
    {
        ++index;
    }
    if (index == tickets.size())
    {
        cout << "Ticket #" << number << " was not found.\n";
        return;
    }

    const Ticket& ticket = tickets[index];
    const string title = "Ticket #" + to_string(ticket.getNumber());
    string rule = "";
    for (int column = 0; column < CONSOLE_WIDTH; ++column)
    {
        rule += '=';
    }
    cout << '\n' << rule << '\n'
         << setw((CONSOLE_WIDTH + static_cast<int>(title.size())) / 2) << title
         << '\n' << rule << '\n';
    cout << left
         << "  " << setw(DETAIL_LABEL_WIDTH) << "Status"
         << " : " << STATUS_NAMES[static_cast<int>(ticket.getStatus()) - 1] << '\n'
         << "  " << setw(DETAIL_LABEL_WIDTH) << "Problem type"
         << " : " << PROBLEM_NAMES[static_cast<int>(ticket.getProblemType()) - 1] << '\n'
         << "  " << setw(DETAIL_LABEL_WIDTH) << "Customer ID"
         << " : " << ticket.getCustomer().getId() << '\n'
         << "  " << setw(DETAIL_LABEL_WIDTH) << "Customer name"
         << " : " << ticket.getCustomer().getName() << '\n'
         << "  " << setw(DETAIL_LABEL_WIDTH) << "Description"
         << " : " << ticket.getDescription() << '\n' << right;

    cout << "\n0. Back to menu\n";
    const int lastStatus = static_cast<int>(Status::Resolved);
    for (int choice = 1; choice <= lastStatus; ++choice)
    {
        cout << choice << ". " << STATUS_NAMES[choice - 1] << '\n';
    }

    int status;
    if (!readNumber("New status (0 to go back): ", 0, lastStatus, status)
        || status == 0)
    {
        return;
    }

    vector<Ticket> updatedTickets = tickets;
    updatedTickets[index].setStatus(static_cast<Status>(status));
    if (saveTickets(FILE_NAME, updatedTickets))
    {
        tickets = updatedTickets;
        cout << "Ticket #" << number << " is now " << STATUS_NAMES[status - 1] << ".\n";
    }
}

int main()
{
    vector<Ticket> tickets;
    string error;
    if (!loadTickets(FILE_NAME, tickets, error))
    {
        cerr << "Startup error: " << error << " The data file was left unchanged.\n";
        cout << "Press Enter to close.\n";
        cin.get();
        return 1;
    }

    const string title = "Tech Support Ticket Tracker";
    string titleRule = "";
    string menuRule = "";
    for (int column = 0; column < CONSOLE_WIDTH; ++column)
    {
        titleRule += '=';
        menuRule += '-';
    }

    const int columnWidths[4] = {NUMBER_WIDTH, STATUS_WIDTH, PROBLEM_WIDTH,
                                 CUSTOMER_WIDTH};
    string tableRule = "+";
    for (int column = 0; column < 4; ++column)
    {
        for (int dash = 0; dash < columnWidths[column] + 2; ++dash)
        {
            tableRule += '-';
        }
        tableRule += '+';
    }
    tableRule += '\n';

    const int menuColumnWidth = CONSOLE_WIDTH / 2;
    cout << '\n' << titleRule << '\n'
         << setw((CONSOLE_WIDTH + static_cast<int>(title.size())) / 2) << title
         << '\n' << titleRule << "\nTickets loaded: " << tickets.size() << '\n';

    int choice = -1;
    while (choice != 0)
    {
        cout << '\n' << menuRule << '\n' << left
             << setw(menuColumnWidth) << "  1. Create a ticket"
             << "3. View or update a ticket\n"
             << setw(menuColumnWidth) << "  2. List tickets"
             << "0. Exit\n" << right << menuRule << '\n';

        if (!readNumber("Choice: ", 0, 3, choice))
        {
            choice = 0;
        }
        else if (choice == 1)
        {
            createTicket(tickets);
        }
        else if (choice == 2 && tickets.empty())
        {
            cout << "No tickets yet.\n";
        }
        else if (choice == 2)
        {
            cout << '\n' << tableRule << left
                 << "| " << setw(NUMBER_WIDTH) << "Ticket"
                 << " | " << setw(STATUS_WIDTH) << "Status"
                 << " | " << setw(PROBLEM_WIDTH) << "Problem type"
                 << " | " << setw(CUSTOMER_WIDTH) << "Customer" << " |\n" << tableRule;

            for (const Ticket& ticket : tickets)
            {
                string name = ticket.getCustomer().getName();
                for (int index = 0; index < static_cast<int>(name.size()); ++index)
                {
                    if (name[index] == '\t')
                    {
                        name[index] = ' ';
                    }
                }
                if (static_cast<int>(name.size()) > CUSTOMER_WIDTH)
                {
                    name = name.substr(0, CUSTOMER_WIDTH - 3) + "...";
                }
                const string ticketNumber = "#" + to_string(ticket.getNumber());
                const int status = static_cast<int>(ticket.getStatus());
                const int problem = static_cast<int>(ticket.getProblemType());
                cout << "| " << setw(NUMBER_WIDTH) << ticketNumber
                     << " | " << setw(STATUS_WIDTH) << STATUS_NAMES[status - 1]
                     << " | " << setw(PROBLEM_WIDTH) << PROBLEM_NAMES[problem - 1]
                     << " | " << setw(CUSTOMER_WIDTH) << name << " |\n";
            }
            cout << tableRule << right;
        }
        else if (choice == 3)
        {
            viewOrUpdateTicket(tickets);
        }
    }

    cout << "Goodbye.\n";
    return 0;
}
