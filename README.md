# Queue Line System - C++

A ticket queue management system similar to banks or hospitals.

## Features
- Issue tickets with automatic numbering
- Track waiting and served clients
- Print tickets in LTR/RTL direction
- Calculate expected serve time

## Methods
IssueTicket() | ServeNextClient() | WhoIsNext() | PrintInfo()
PrintTicketsLineRTL() | PrintTicketsLineLTR() | PrintAllTickets()
WaitingClients() | ServedClients()

## Nested Class: clsTickets
Handles individual ticket info (number, time, waiting time)

## Dependencies
- clsData.h (for date/time functions)
