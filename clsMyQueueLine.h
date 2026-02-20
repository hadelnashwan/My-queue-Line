#pragma once
#include<iostream>
#include<queue>
#include<ctime>
#include<string>
#include"clsData.h"

using namespace std;



class clsMyQueueLine
{
private:
	
	    string _prefix;
		int _TotalTickets=0;
		short _AverageServeTime = 0;


	class clsTickets
	{

	private:
		short _Number = 0;
		string _Prefix;
		string _TicketTime;
		short _WaitingClients = 0;
		short _AverageServeTime = 0;
		short _ExpectedServeTime = 0;

	public:

		clsTickets(string Prefix , short Number , short WaitingClients, short AverageServeTime)
		{
			_Number = Number;
			_TicketTime =clsDate::GetSystemDateTimeString();
			_Prefix = Prefix;
			_WaitingClients = WaitingClients;
			_AverageServeTime = AverageServeTime;
		}

		string Prefix()
		{
			return _Prefix;
		}

		short Number()
		{
			return _Number;
		}

		string FullNumber()
		{
			return _Prefix + to_string(_Number);
		}

		string TicketTime()
		{
			return _TicketTime;
		}

		short WaitingClients()
		{
			return _WaitingClients;
		}

		short ExpectedServeTime()
		{
			return _AverageServeTime* _WaitingClients;
		}

		void Print()
		{
			cout << "\n\t\t\t  _______________________\n";
			cout << "\n\t\t\t\t    " << FullNumber();
			cout << "\n\n\t\t\t    " << _TicketTime;
			cout << "\n\t\t\t    Waiting Clients = " << _WaitingClients;
			cout << "\n\t\t\t      Serve Time In";
			cout << "\n\t\t\t       " << ExpectedServeTime() << " Minutes.";
			cout << "\n\t\t\t  _______________________\n";
		}



	};

	
public:

	queue<clsTickets> clsMyQueue;


	clsMyQueueLine(string prefix, short AverageServeTime)
	{
		_prefix = prefix;
		_TotalTickets = 0;
		_AverageServeTime = AverageServeTime;
	}

	int WaitingClients()
	{
		return clsMyQueue.size();
	}

	string WhoIsNext()
	{
		if (clsMyQueue.empty())
			return "No Clients Left.";
		else
			return clsMyQueue.front().FullNumber();
	}



	void PrintInfo()
	{
		cout << "\n\n\t\t_____________________________________\n";
		cout << "\n\t\t\t\t Queue Info \n";
		cout << "\n\n\t\t_____________________________________\n";
		cout << "\n\t\t\tPrefix         = " << _prefix << endl;
		cout << "\n\t\t\tTotal Tickets  = " << _TotalTickets << endl;
		cout << "\n\t\t\tServed Clients = " <<ServedClients() << endl;
		cout << "\n\t\t\twaiting Client = " << WaitingClients() << endl;
		cout << "\n\n\t\t_____________________________________\n";

	}
	 
	void PrintTicketsLineRTL()
	{
		if (clsMyQueue.empty())
			cout << "\n\t\tTickets: No Tickets. ";
		else
			cout << "\n\t\tTickets: ";

		//we copy the queue in order not to lose the original
		queue<clsTickets>TempQueueLine =clsMyQueue ;

		while (!TempQueueLine.empty())
		{
			clsTickets Ticket = TempQueueLine.front();
			cout << " " << Ticket.FullNumber()<<" <-- ";
			TempQueueLine.pop();
		}
		cout << "\n";
	}

	void PrintTicketsLineLTR()
	{
		if (clsMyQueue.empty())
			cout << "\n\t\tTickets: No Tickets. ";
		else
			cout << "\n\t\tTickets: ";
		//we copy the queue in order not to lose the original
		queue<clsTickets>TempQueueLine = clsMyQueue;
		stack<clsTickets>TempStackLine;

		while (!TempQueueLine.empty())
		{
			TempStackLine.push(TempQueueLine.front());
			TempQueueLine.pop();
		}

		while (!TempStackLine.empty())
		{
			clsTickets Ticket = TempStackLine.top();
			cout << " " << Ticket.FullNumber() << " --> ";
			TempStackLine.pop();
		}
		cout << "\n";
	}

	void PrintAllTickets()
	{
		cout << "\n\n\t\t\t       ---Tickets---";

		if (clsMyQueue.empty())
			cout << "\n\n\t\t\t     ---No Tickets---\n";

		//we copy the queue in order not to lose the original
		queue <clsTickets> TempQueueLine = clsMyQueue;


		while (!TempQueueLine.empty())
		{
			TempQueueLine.front().Print();
			TempQueueLine.pop();
		}
	}

	void IssueTicket()
	{
		_TotalTickets++;
		clsTickets Ticket(_prefix, _TotalTickets, WaitingClients(), _AverageServeTime);
		clsMyQueue.push(Ticket);
	}

	short ServedClients()
	{
		return  _TotalTickets - WaitingClients();
	}

	
	bool ServeNextClient()
	{
		if (clsMyQueue.empty())
			return false;

		clsMyQueue.pop();
		return true;
	}


};

