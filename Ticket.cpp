#include "Ticket.h"

Customer::Customer()
{
    id = "";
    name = "";
}

Customer::Customer(const std::string& customerId, const std::string& customerName)
{
    id = customerId;
    name = customerName;
}

const std::string& Customer::getId() const
{
    return id;
}

const std::string& Customer::getName() const
{
    return name;
}

Ticket::Ticket(int ticketNumber, const Customer& ticketCustomer,
               ProblemType type, const std::string& text)
{
    number = ticketNumber;
    customer = ticketCustomer;
    problemType = type;
    description = text;
    status = Status::Open;
}

int Ticket::getNumber() const
{
    return number;
}

const Customer& Ticket::getCustomer() const
{
    return customer;
}

ProblemType Ticket::getProblemType() const
{
    return problemType;
}

const std::string& Ticket::getDescription() const
{
    return description;
}

Status Ticket::getStatus() const
{
    return status;
}

void Ticket::setStatus(Status newStatus)
{
    status = newStatus;
}
