#ifndef TICKET_FILE_H
#define TICKET_FILE_H

#include <string>
#include <vector>
#include "Ticket.h"

bool loadTickets(const std::string& fileName, std::vector<Ticket>& tickets,
                 std::string& error);
bool saveTickets(const std::string& fileName,
                 const std::vector<Ticket>& tickets);

#endif
