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

string repeatChar(char symbol, int count)
{
    string result = "";
    for (int index = 0; index < count; ++index)
    {
        result += symbol;
    }
    return result;
}

string trim(const string& text)
{
    int first = 0;
    int last = static_cast<int>(text.size());
    while (first < last && isspace(static_cast<unsigned char>(text[first])))
    {
        ++first;
    }
    while (last > first && isspace(static_cast<unsigned char>(text[last - 1])))
    {
        --last;
    }
    return text.substr(first, last - first);
}

// Returns false if the input ends before a valid number is entered.
bool readNumber(const string& prompt, int minimum, int maximum, int& value)
{
    string line;
    cout << prompt;
    while (getline(cin, line))
    {
        const string text = trim(line);
        bool valid = !text.empty();
        int result = 0;
        for (int index = 0; valid && index < static_cast<int>(text.size()); ++index)
        {
            if (!isdigit(static_cast<unsigned char>(text[index])))
            {
                valid = false;
            }
            else
            {
                result = result * 10 + (text[index] - '0');
                if (result > maximum)
                {
                    valid = false;
                }
            }
        }

        if (valid && result >= minimum)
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

    const string prompts[3] = {"Customer ID: ", "Customer name: ", "Description: "};
    string answers[3];
    for (int index = 0; index < 3; ++index)
    {
        while (true)
        {
            cout << prompts[index];
            string answer;
            if (!getline(cin, answer))
            {
                return;
            }

            answers[index] = trim(answer);
            if (!answers[index].empty())
            {
                break;
            }
            cout << "This field is required.\n";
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
    const Customer customer(answers[0], answers[1]);
    vector<Ticket> updatedTickets = tickets;
    updatedTickets.push_back(Ticket(number, customer,
                                    static_cast<ProblemType>(problemType),
                                    answers[2]));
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
    const string rule = repeatChar('=', CONSOLE_WIDTH);
    cout << '\n' << rule << '\n'
         << repeatChar(' ', (CONSOLE_WIDTH - static_cast<int>(title.size())) / 2)
         << title << '\n' << rule << '\n';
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

void listTickets(const vector<Ticket>& tickets)
{
    if (tickets.empty())
    {
        cout << "No tickets yet.\n";
        return;
    }

    const string rule = "+" + repeatChar('-', NUMBER_WIDTH + 2)
                      + "+" + repeatChar('-', STATUS_WIDTH + 2)
                      + "+" + repeatChar('-', PROBLEM_WIDTH + 2)
                      + "+" + repeatChar('-', CUSTOMER_WIDTH + 2) + "+\n";
    cout << '\n' << rule << left
         << "| " << setw(NUMBER_WIDTH) << "Ticket"
         << " | " << setw(STATUS_WIDTH) << "Status"
         << " | " << setw(PROBLEM_WIDTH) << "Problem type"
         << " | " << setw(CUSTOMER_WIDTH) << "Customer" << " |\n" << rule;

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
        const string number = "#" + to_string(ticket.getNumber());
        const int status = static_cast<int>(ticket.getStatus());
        const int problem = static_cast<int>(ticket.getProblemType());
        cout << "| " << setw(NUMBER_WIDTH) << number
             << " | " << setw(STATUS_WIDTH) << STATUS_NAMES[status - 1]
             << " | " << setw(PROBLEM_WIDTH) << PROBLEM_NAMES[problem - 1]
             << " | " << setw(CUSTOMER_WIDTH) << name << " |\n";
    }
    cout << rule << right;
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
    const string titleRule = repeatChar('=', CONSOLE_WIDTH);
    const string menuRule = repeatChar('-', CONSOLE_WIDTH);
    const int menuColumnWidth = CONSOLE_WIDTH / 2;
    cout << '\n' << titleRule << '\n'
         << repeatChar(' ', (CONSOLE_WIDTH - static_cast<int>(title.size())) / 2)
         << title << '\n'
         << titleRule << "\nTickets loaded: " << tickets.size() << '\n';

    while (cin)
    {
        cout << '\n' << menuRule << '\n' << left
             << setw(menuColumnWidth) << "  1. Create a ticket"
             << "3. View or update a ticket\n"
             << setw(menuColumnWidth) << "  2. List tickets"
             << "0. Exit\n" << right << menuRule << '\n';
        int choice;
        if (!readNumber("Choice: ", 0, 3, choice) || choice == 0)
        {
            break;
        }

        switch (choice)
        {
            case 1:
                createTicket(tickets);
                break;
            case 2:
                listTickets(tickets);
                break;
            case 3:
                viewOrUpdateTicket(tickets);
                break;
        }
    }

    cout << "Goodbye.\n";
    return 0;
}
