#ifndef TICKET_H
#define TICKET_H

#include <string>

enum class ProblemType
{
    Hardware = 1,
    Software,
    Network,
    AccountAccess,
    Other
};

enum class Status
{
    Open = 1,
    InProgress,
    Resolved
};

const int MAX_TICKET_NUMBER = 999999;

const std::string PROBLEM_NAMES[5] = {
    "Hardware", "Software", "Network", "Account Access", "Other"
};
const std::string STATUS_NAMES[3] = {"Open", "In Progress", "Resolved"};

class Customer
{
public:
    Customer();
    Customer(const std::string& customerId, const std::string& customerName);

    const std::string& getId() const;
    const std::string& getName() const;

private:
    std::string id;
    std::string name;
};

class Ticket
{
public:
    Ticket(int ticketNumber, const Customer& ticketCustomer,
           ProblemType type, const std::string& text);

    int getNumber() const;
    const Customer& getCustomer() const;
    ProblemType getProblemType() const;
    const std::string& getDescription() const;
    Status getStatus() const;

    void setStatus(Status newStatus);

private:
    int number;
    Customer customer;
    ProblemType problemType;
    std::string description;
    Status status;
};

#endif
