#include<iostream>
#include<string>
#include<fstream>
using namespace std;
struct flight 
{
	string flightid;
	string fromcity;
	string tocity;
	double fare;
	int totalseat;
	string starttime;
	string endtime;
	string classtype;
};
struct booked 
{
	string date;
	string pessengerid;
	string flightid;
	string classtype;
};
struct passenger 
{
	string name;
	string pessengerid;
};
void mainmenu();
bool pessengerlogin();
bool pessengersinup();
bool adminlogin();
void adminmenue();
void changepassword();
void viewpessenger();
bool addpessenger(string name, string id);
bool updatepessengername();
bool updatepessengerflightdate();
bool canbooktoday(string passengerid, string date);
bool viewflight();
void addflihgt();
void removeflight();
void removepessenger(string removeid);
void passengerreport();
void check_seat_for_date();
void search_flight_city_to_city();
void flightreport();
void pessengermenue();
void myreport();
void admin();
int main() 
{

	cout << " *********************************************************************************************************************\n";
	cout << " *********************************************************************************************************************\n";
	cout << "                                                                                                                    \n";
	cout << "  *********  *********  ***   ***      *********  *********  *********  ***        *********  ****      ***  *********  \n";
	cout << "  *********  *********  ***  ***       *********  *********  *********  ***        *********  *****     ***  *********  \n";
	cout << "  ***   ***  ***   ***  *** ***        ***   ***     ***     ***   ***  ***           ***     *** **    ***  ***        \n";
	cout << "  *********  *********  *** **         *********     ***     *********  ***           ***     ***  **   ***  *********  \n";
	cout << "  *********  *********  *** **         *********     ***     *********  ***           ***     ***   **  ***  *********  \n";
	cout << "  ***        ***   ***  *** ***        ***   ***     ***     *** ***    ***           ***     ***    ** ***  ***        \n";
	cout << "  ***        ***   ***  ***  ***       ***   ***  *********  ***  ***   *********  *********  ***     *****  *********  \n";
	cout << "  ***        ***   ***  ***   ***      ***   ***  *********  ***   ***  *********  *********  ***      ****  *********  \n";
	cout << "                                                                                                                    \n";
	cout << " *********************************************************************************************************************\n";
	cout << " *********************************************************************************************************************\n";
	mainmenu();

}
//                                    MAINMENU
void mainmenu() {
	int option;
	string username;
	do
	{
		system("color 0E");
		cout << "\n\n ====MAIN MENU====\n";
		cout << " 1. Passenger Login \n ";
		cout << "2. Passenger Sign up \n ";
		cout << "3. Admin Login \n ";
		cout << "4. Exit  \n ";
		cout << "Enter Your Option : ";
		cin >> option;
		if (option < 1 || option>4) {
			cout << "\nInvalid Option \nPlease Select Between 1 to 4  ";
			cout << "\n ";
		}
	} while (option < 1 || option>4);
	if (option == 1) {
		if (pessengerlogin()) {
			pessengermenue();
		}
		else {
			mainmenu();
		}

	}
	else if (option == 2) {
		if (pessengersinup()) {
			mainmenu();
		}
	}
	else if (option == 3) {
		if (adminlogin()) {
			adminmenue();
		}
		else
			mainmenu();
	}
	else if (option == 4) {
		cout << "Good Bye ";
		exit(0);
	}
	
}
//                                        PASSENGER SINUP
bool pessengersinup()
{
	string username, password;

	cout << "\n\n====Pessenger Sign up====\n";
	cout << "Enter Username: ";
	cin >> username;
	cout << "Enter Password: ";
	cin >> password;

	ofstream file("pessengerlogin.txt", ios::app);
	file << username << " " << password << endl;
	file.close();

	cout << "\nRegistration Successful!\n";
	return true;
}
//                                         PASSENGER LOGIN
bool pessengerlogin()
{
	string username, password, u, p;

	cout << "\n\n====Pessenger Login====\n";
	cout << "Enter Username: ";
	cin >> username;
	cout << "Enter Password: ";
	cin >> password;

	ifstream file("pessengerlogin.txt");

	bool found = false;
	while (file >> u >> p) {
		if (u == username && p == password) {
			found = true;
			break;
		}
	}
	file.close();
	if (found) {
		cout << "\nLogin Successfully ";
	}
	else
		cout << "\nUser Not Found ";

	return found;
}
//                                                ADMIN LOGIN
bool adminlogin() {
	string adminid, key, fileid, filekey;
	int c = 0;
	int a = 2;
	do {
		cout << "\n\n====Admin Login====\n";
		cout << "Enter Admin Id : ";
		cin >> adminid;
		cout << "Enter Password : ";
		cin >> key;
		ifstream file("admin.txt");
		file >> fileid >> filekey;
		file.close();
		if (adminid == fileid && key == filekey) {
			return true;
		}
		if (adminid != fileid || key != filekey) {
			if (c > 1) {
				cout << "Access Denied!";
				return false;
				break;
			}
			if (adminid != fileid) {
				cout << "Invalid Id \n";

			}
			if (key != filekey) {
				cout << "Invalid Password  \n";
			}
			cout << "Atempt Left " << a << endl << endl;
			c++;
			a--;
		}
	} while (adminid != fileid || key != filekey);

}
//                                                  CHANGE ADMIN PASSWORD
void changepassword() {
	string newpass, newid, oldpass, oldid, fid, fpass;
	int c = 0, a = 2;
	cout << "\n\n====Change Password====\n";
	do
	{
		cout << "\nEnter Old Id : ";
		cin >> oldid;
		cout << "Enter Old Password : ";
		cin >> oldpass;
		ifstream outfile("admin.txt");
		outfile >> fid >> fpass;
		outfile.close();
		if (oldid == fid && oldpass == fpass) {

			cout << "\nEnter New Id :";
			cin >> newid;
			cout << "Enter New Password ";
			cin >> newpass;
			ofstream file("admin.txt");
			file << newid << " " << newpass;
			cout << "\nPassword Changed Successfully\n";
			file.close();
			mainmenu();
		}
		if (oldid != fid || oldpass != fpass) {
			if (c > 1) {
				cout << "Sorry! You Cannot Change Password";
				adminmenue();
				break;
			}
			if (oldid != fid) {
				cout << "Invalid Id \n";

			}
			if (oldpass != fpass) {
				cout << "Invalid Password  \n";
			}
			cout << "Atempt Left " << a << endl << endl;
			c++;
			a--;
		}
	} while (oldid != fid || oldpass != fpass);


}
//                                                 ADMIN MENU
void adminmenue() {
	int choice;
	do
	{
		system("color 0A");
		cout << "\n\n=====Admin Menu=====\n";
		cout << "1. Change Password \n";
		cout << "2. View Passenger \n";
		cout << "3. Add passenger \n";
		cout << "4. Remove Passenger \n";
		cout << "5. Update Passenger Record\n";
		cout << "6. View Flight \n";
		cout << "7. Add Flight \n";
		cout << "8. Remove Flight \n";
		cout << "9. Passenger Report \n";
		cout << "10. Flight Inventry Report \n";
		cout << "0. Main Menu \n";
		cout << "Enter a Choice (0 to 10) : ";
		cin >> choice;
		if (choice < 0 || choice >10) {
			cout << "\n Invalid Input \n Enter Again ";
		}
	} while (choice < 0 || choice>10);
	string name, id;
	int ch;
	switch (choice) {
	case 1:changepassword();
		break;
	case 2:viewpessenger();
		break;
	case 3:
		cout << "\n\n====Add Passenger=====\n";
		cin.ignore();
		cout << "Enter Passenger Name : ";
		getline(cin, name);
		cout << "Enter Passenger Id   : ";
		getline(cin, id);
		addpessenger(name, id);
		admin();
		break;
	case 4:cout << "\n\n====Remove Passenger====\n";
		cout << "Enter Passenger Id      : ";
		cin >> id;
		removepessenger(id);
		admin();
		break;
	case 5:
		cout << "\n\n====Update Passenger Record=====\n";
		do
		{
			cout << "1. Update  Name \n";
			cout << "2. Update Flight And Date\n";
			cout << "Enter Your Choice(1 or 2) : ";
			cin >> ch;
			if (ch < 1 || ch >2) {
				cout << "Invalid Input \n Enter Again \n\n";
			}
		} while (ch < 1 || ch > 2);
		if (ch ==1) {
			updatepessengername();
			admin();
		}
		if (ch == 2) {
			updatepessengerflightdate();
			admin();
		}
		break;
	case 6: viewflight();
		admin();
		break;
	case 7: addflihgt();
		break;
	case 8:removeflight();
		break;
	case 9: passengerreport();
		break;
	case 10:flightreport();
		break;
	case 0:mainmenu();
		break;
		system("color 07");
	}
}
//                                                   VIEW PASSENGER
void viewpessenger() {
	ifstream flightfile("flight.txt");
	ifstream booking("booking.txt");
	ifstream pessenger("pessenger.txt");
	flight f;
	passenger p;
	string pessengerline,i,d;
	booked b;
	while (flightfile >> f.flightid >> f.fromcity >> f.tocity >> f.fare >> f.totalseat >> f.starttime >> f.endtime>>f.classtype) {
		cout << "\n\n====View Passenger====\n";
		cout << "\nFlight Id  " << f.flightid << " \nFrom " << f.fromcity << " --> " << f.tocity << "\n Departure Time " << f.starttime << "  Arrival Time " << f.endtime << " \tFare " << f.fare << " Class " << f.classtype;
		cout << "\nPassenger \n";
		bool found = false;
		booking.clear();
		booking.seekg(0);
		while (booking >> b.flightid >> b.pessengerid >> b.date>>b.classtype) {
			if (b.flightid == f.flightid ) {
				
					pessenger.clear();
					pessenger.seekg(0);
					
					while (getline(pessenger, pessengerline)) {
						int pos = pessengerline.find('|');
						if (pos == string::npos) continue;
						p.pessengerid = pessengerline.substr(0, pos);
						p.name = pessengerline.substr(pos + 1);
						if (b.pessengerid == i && b.date == d) continue;
						if (p.pessengerid == b.pessengerid) {
							cout << "Id "<<p.pessengerid << " Name --> " << p.name << "  Date  " << b.date << "\n";
							found = true;
							 i = p.pessengerid;
							 d = b.date;
						}

					}
					
				

			}
		}

		if (!found) {
			cout << "NO Passenger Booked ";
		}
	}
	flightfile.close();
	booking.close();
	pessenger.close();
	int c;
	do
	{
		cout << "\n\n1. Admin Menu ";
		cout << "\n2. Main Menu ";
		cout << "\nEnter Choice 1 or 2 : ";
		cin >> c;
		if (c < 1 || c>2) {
			cout << "Invalid Input ";
		}
	} while (c < 1 || c>2);
	switch (c) {
	case 1:adminmenue();
		break;
	case 2:mainmenu();
		break;
	}
}
//                                                     DATE CHECK SAME ID
bool canbooktoday(string passengerid, string date) {
	ifstream booking("booking.txt");
	booked b;
	while (booking >> b.flightid >> b.pessengerid >> b.date>>b.classtype) {
		if (b.pessengerid == passengerid && b.date == date) {
			booking.close();
			return false;
		}
	}
	booking.close();
	return true;
}
//                                                  ADD PASSANGER
bool addpessenger(string name, string id) {

	flight f;
	booked b;
	passenger p;
	string line, flightid;
	bool found = false;
	for (int i = 0; i < name.length(); i++) {
          name[i] = toupper(name[i]);
	}

	p.name = name;


	p.pessengerid = id;


	ifstream flights("flight.txt");
	cout << "\n\nAvailable Flight ";
	while (flights >> f.flightid >> f.fromcity >> f.tocity >> f.fare >> f.totalseat >> f.starttime >> f.endtime>>f.classtype) {
		cout << "\n\nFlight Id " << f.flightid << " \n" << f.fromcity << " --> " << f.tocity << " \n Departure Time " << f.starttime << " Arrival Time " << f.endtime << " Fare " << f.fare<<" Class "<<f.classtype;
	}

	flights.clear();
	flights.seekg(0);


	do {
		cout << "\n\nEnter Flight ID to Assign     : ";
		cin >> flightid;

		found = false;
		while (flights >> f.flightid >> f.fromcity >> f.tocity >> f.fare >> f.totalseat >> f.starttime >> f.endtime>>f.classtype) {
			if (flightid == f.flightid) {
				found = true;
				break;
			}
		}
		if (!found) {
			cout << " Invalid Flight ID. Try again.\n";
			flights.clear();
			flights.seekg(0);
		}

	} while (!found);

	flights.close();
	booked bb;
	ifstream file("booking.txt");
	int book;
	do
	{
		book = 0;
		cout << "\n\nEnter Travel Date (DD/MM/YYYY) : ";
		cin >> b.date;
		if (!canbooktoday(p.pessengerid, b.date)) {
			cout << "Passenger Already Booked On This Date \n Enter Another Date ";
		}
		while (file >> bb.flightid >> bb.pessengerid >> bb.date>>bb.classtype) {
			if (bb.flightid == flightid && bb.date == b.date) {
				book++;
			}
		}
		file.close();
		if (book >= f.totalseat) {
			cout << "Flight Is Full On This Date \n Enter Next Date ";
		}
	} while (book >= f.totalseat || !canbooktoday(p.pessengerid, b.date));
	ofstream pessenger("pessenger.txt", ios::app);
	pessenger << p.pessengerid << "|" << p.name << endl;
	pessenger.close();
	ofstream booking("booking.txt", ios::app);
	booking << flightid << " " << p.pessengerid << " " << b.date <<" "<<f.classtype<< endl;
	booking.close();
	cout << "\n Passenger Added Successfully ";

	return true;
}
//                                                   VIEW FLIGHT BY DATE
bool viewflightbydate(string date) {
	flight f;
	ifstream flightfile("flight.txt");
	if (!flightfile) {
		cout << "Flight file not Found!\n";
		return false;
	}

	cout << "\n\n===== Flight Seat Availability =====\n";

	while (flightfile >> f.flightid >> f.fromcity >> f.tocity
		>> f.fare >> f.totalseat
		>> f.starttime >> f.endtime>>f.classtype) {
		int book = 0;
		ifstream booking("booking.txt");
		booked b;

		while (booking >> b.flightid >> b.pessengerid >> b.date>>b.classtype) {
			if (b.flightid == f.flightid && b.date == date) {
				book++;
			}
		}
		booking.close();

		int available = f.totalseat - book;

		cout << "\nFlight ID     : " << f.flightid
			<< "\nRoute          : " << f.fromcity << " --> " << f.tocity
			<< "\nDeparture Time : " << f.starttime
			<< "\nArrival Time   : " << f.endtime
			<<"\nClass           : "<<f.classtype
			<< "\nFare           : " << f.fare
			<< "\nTotal Seats    : " << f.totalseat
			<< "\nBooked Seats   : " << book
			<< "\nAvailable      : " << available
			<< "\n------------------------------";
	}

	flightfile.close();
	return true;

}
//                                                  VEIW FLIGHT
bool viewflight() {
	flight f;
	ifstream flight("flight.txt");
	while (flight >> f.flightid >> f.fromcity >> f.tocity >> f.fare >> f.totalseat >> f.starttime >> f.endtime >>f.classtype) {
		cout << "\n\nFlight Id " << f.flightid << " \t" << f.fromcity << " ----> " << f.tocity << " Class "<<f.classtype<<" \n Departure Time " << f.starttime << "\t Arrival Time " << f.endtime << "\n Fare " << f.fare;
	}
	flight.close();
	string date;
	cout << "\nTo Check Seats Available Enter Travel Date (DD/MM/YYYY): ";
	cin >> date;
	viewflightbydate(date);
	return true;
}
//																ADD FLIGHT
void addflihgt() {
	flight ff;

	flight f;
	bool found;
	do
	{
		found = false;
		cout << "\n\n====Add Flight====";
		cout << "\nEnter New Flight Id                                : ";
		cin >> ff.flightid;
		ifstream file("flight.txt");
		if (file.is_open()) {
			while (file >> f.flightid >> f.fromcity >> f.tocity >> f.fare >> f.totalseat >> f.starttime >> f.endtime>>f.classtype) {
				if (f.flightid == ff.flightid) {
					found = true;
					break;
				}
			}
			file.close();
		}
		if (found) {
			cout << "Flight Id Already Enterd \n Enter New Id ";
		}

	} while (found);
	cin.ignore();
	cout << "Enter From City                                    : ";
	getline(cin, ff.fromcity);
	for (int i = 0; i < ff.fromcity.length(); i++) {
		ff.fromcity[i] = toupper(ff.fromcity[i]);
	}
	cout << "Enter Destination                                  : ";
	getline(cin, ff.tocity);
	for (int i = 0; i < ff.tocity.length(); i++) {
		ff.tocity[i] = toupper(ff.tocity[i]);
	}
	cout << "Enter Class Type Of Flight(Economy Business First) : ";
	getline(cin , ff.classtype);
	cout << "Enter Departure Time (HH:MM)                       : ";
	cin >> ff.starttime;
	cout << "Enter Arrival Time (HH:MM)                         : ";
	cin >> ff.endtime;
	cout << "Enter Fare(Rs)                                     : ";
	cin >> ff.fare;
	cout << "Enter Total Number Of Seat                         : ";
	cin >> ff.totalseat;
	ofstream flight("flight.txt", ios::app);
	flight << ff.flightid << " " << ff.fromcity << " " << ff.tocity << " " << ff.fare << " " << ff.totalseat << " " << ff.starttime << " " << ff.endtime <<" "<<ff.classtype<< endl;
	flight.close();
	cout << "Flight Added Successfully ";
	int c;
	do
	{
		cout << "\n\n1. Admin Menu ";
		cout << "\n2. Main Menu ";
		cout << "\nEnter Choice 1 or 2 : ";
		cin >> c;
		if (c < 1 || c>2) {
			cout << "Invalid Input ";
		}
	} while (c < 1 || c>2);
	switch (c) {
	case 1:adminmenue();
		break;
	case 2:mainmenu();
		break;
	}
}
//                                                          REMOVE FLIGHT
void removeflight() {

	string removeid;
	cout << "\n\n==== Remove Flight ====\n";
	cout << "Enter Flight ID to remove: ";
	cin >> removeid;

	ifstream flights("flight.txt");
	ofstream temp("temp.txt");
	flight f;
	bool found = false;


	while (flights >> f.flightid >> f.fromcity >> f.tocity >> f.fare >> f.totalseat >> f.starttime >> f.endtime>>f.classtype) {
		if (f.flightid == removeid) {
			found = true;
		}
		else {
			temp << f.flightid << " " << f.fromcity << " " << f.tocity << " " << f.fare << " " << f.totalseat << " " << f.starttime << " " << f.endtime <<" "<<f.classtype<< endl;
		}
	}

	flights.close();
	temp.close();

	if (!found) {
		cout << " Flight ID not found.\n";
		remove("temp.txt");
		return;
	}

	remove("flight.txt");
	rename("temp.txt", "flight.txt");


	ifstream booking("booking.txt");
	ofstream tempBooking("tempBooking.txt");

	booked b;

	while (booking >> b.flightid >> b.pessengerid >> b.date>>b.classtype) {
		if (b.flightid != removeid) {
			tempBooking << b.flightid << " " << b.pessengerid << " " << b.date <<" "<<b.classtype<< endl;
		}
	}

	booking.close();
	tempBooking.close();

	remove("booking.txt");
	rename("tempBooking.txt", "booking.txt");
	if (found) {
		cout << "\n Flight removed Successfully!\n";
	}
	int c;
	do
	{
		cout << "\n\n1. Admin Menu ";
		cout << "\n2. Main Menu ";
		cout << "\nEnter Choice 1 or 2 : ";
		cin >> c;
		if (c < 1 || c>2) {
			cout << "Invalid Input ";
		}
	} while (c < 1 || c>2);
	switch (c) {
	case 1:adminmenue();
		break;
	case 2:mainmenu();
		break;
	}
}
//                                                   REMOVE PASSENGER 

void removepessenger(string removeid) {
	string d;
	cout << "Enter Date (DD/MM/YYYY): ";
	cin >> d;
	ifstream booking("booking.txt");
	ofstream tempBooking("tempBooking.txt");

	booked b;
	bool bookingFound = false;
	while (booking >> b.flightid >> b.pessengerid >> b.date >> b.classtype) {

		if (b.pessengerid == removeid && b.date == d) {
			bookingFound = true; 
		}
		else {
			tempBooking << b.flightid << " "
				<< b.pessengerid << " "
				<< b.date << " "
				<< b.classtype << endl;
		}
	}
	booking.close();
	tempBooking.close();
	if (!bookingFound) {
		cout << "\nBooking not found for this Passenger on this Date!\n";
		remove("tempBooking.txt");
		return;
	}
	remove("booking.txt");
	rename("tempBooking.txt", "booking.txt");
	ifstream check("booking.txt");
	bool stillBooked = false;
	while (check >> b.flightid >> b.pessengerid >> b.date >> b.classtype) {
		if (b.pessengerid == removeid) {
			stillBooked = true;
			break;
		}
	}
	check.close();
	if (!stillBooked) {
		ifstream passenger("pessenger.txt");
		ofstream tempPassenger("temp.txt");
		string line, pid, pname;
		while (getline(passenger, line)) {
			int pos = line.find('|');
			if (pos == string::npos) continue;
			pid = line.substr(0, pos);
			pname = line.substr(pos + 1);
			if (pid != removeid) {
				tempPassenger << line << endl;
			}
		}
		passenger.close();
		tempPassenger.close();
		remove("pessenger.txt");
		rename("temp.txt", "pessenger.txt");
	}

	cout << "\nPassenger booking removed successfully!\n";
}

//                                           PASSENGER REPORT 
void passengerreport() {

	ifstream passenger("pessenger.txt");
	ifstream booking("booking.txt");
	ifstream flights("flight.txt");

	string pline, pid, pname,id;
	booked b;
	flight f;
	float total;

	cout << "\n\n====Passenger Report====\n";


	while (getline(passenger, pline)) {

		int pos = pline.find('|');
		if (pos == string::npos) continue;

		pid = pline.substr(0, pos);
		pname = pline.substr(pos + 1);
		if (pid == id) continue;
		cout << "\nPassenger Id: " << pid;
		cout << "\nName: " << pname;
		cout << "\nBookings:\n";

		total = 0;
		bool found = false;

		booking.clear();
		booking.seekg(0);
		
		id = pid;
		while (booking >> b.flightid >> b.pessengerid >> b.date>>b.classtype) {

			if (b.pessengerid == pid) {

				flights.clear();
				flights.seekg(0);

				while (flights >> f.flightid >> f.fromcity >> f.tocity >> f.fare >> f.totalseat >> f.starttime >> f.endtime >> f.classtype) {
					
					if (f.flightid == b.flightid) {
						cout << "-> Date: " << b.date
							<<" Class :"<< b.classtype
							<< " | Flight: " << f.fromcity << " -> " << f.tocity
							<< " | Fare: " << f.fare << endl;
						total += f.fare;
						found = true;
						break;
					}
					
					
				}
			}
		}

		if (!found) {
			cout << "No Bookings Found\n";
		}

		cout << "Total Money Spent: " << total << endl;
		cout << "\n";
	}

	passenger.close();
	booking.close();
	flights.close();
	int c;
	do
	{
		cout << "\n\n1. Admin Menu ";
		cout << "\n2. Main Menu ";
		cout << "\nEnter Choice 1 or 2  : ";
		cin >> c;
		if (c < 1 || c>2) {
			cout << "Invalid Input ";
		}
	} while (c < 1 || c>2);
	switch (c) {
	case 1:adminmenue();
		break;
	case 2:mainmenu();
		break;
	}
}

void check_seat_for_date() {

	string search_fid, search_date;
	cout << "\nEnter Flight Id        : ";
	cin >> search_fid;
	cout << "Enter Date (dd/mm/yyyy) : ";
	cin >> search_date;

	ifstream flights("flight.txt");
	ifstream booking("booking.txt");
	flight f;
	booked b;
	bool found = false;

	while (flights >> f.flightid >> f.fromcity >> f.tocity >> f.fare >> f.totalseat >> f.starttime >> f.endtime>>f.classtype) {

		if (f.flightid == search_fid) {
			found = true;
			int booked = 0;

			booking.clear();
			booking.seekg(0);

			while (booking >> b.flightid >> b.pessengerid >> b.date>>b.classtype) {
				if (b.flightid == search_fid && b.date == search_date) {
					booked++;
				}
			}

			int available = f.totalseat - booked;
			string status = (available > 0) ? "Available" : "Full";

			cout << "\nFlight Id   : " << f.flightid;
			cout << "\nRoute       : " << f.fromcity << " -> " << f.tocity;
			cout << "\nDate        : " << search_date;
			cout << "\nTotal Seats : " << f.totalseat;
			cout << "\nBooked      : " << booked;
			cout << "\nAvailable   : " << available;
			cout << "\nStatus      : " << status << "\n";
			break;
		}
	}

	if (!found) {
		cout << "\nFlight Not Found";
	}

	flights.close();
	booking.close();
	int c;
	do
	{
		cout << "\n\n1. Admin Menu ";
		cout << "\n2. Main Menu ";
		cout << "\nEnter Choice 1 or 2 : ";
		cin >> c;
		if (c < 1 || c>2) {
			cout << "Invalid Input ";
		}
	} while (c < 1 || c>2);
	switch (c) {
	case 1:adminmenue();
		break;
	case 2:mainmenu();
		break;
	}

}
void search_flight_city_to_city() {

	string from_city, to_city, search_date;
	cout << "\nEnter From City        : ";
	cin.ignore();
	getline(cin, from_city);
	for (int i = 0; i < from_city.length(); i++) {
		from_city[i] = toupper(from_city[i]);
	}

	cout << "Enter To City           : ";
	getline(cin, to_city);
	for (int i = 0; i < to_city.length(); i++) {
		to_city[i] = toupper(to_city[i]);
	}
	cout << "Enter Date (dd/mm/yyyy) : ";
	cin >> search_date;

	ifstream flights("flight.txt");
	ifstream booking("booking.txt");
	flight f;
	booked b;
	bool found_any = false;

	cout << "\nAvailable Flights:\n";

	while (flights >> f.flightid >> f.fromcity >> f.tocity >> f.fare >> f.totalseat >> f.starttime >> f.endtime>>f.classtype) {

		if (f.fromcity == from_city && f.tocity == to_city) {

			int booked = 0;

			booking.clear();
			booking.seekg(0);

			while (booking >> b.flightid >> b.pessengerid >> b.date>>b.classtype) {
				if (b.flightid == f.flightid && b.date == search_date) {
					booked++;
				}
			}

			int available = f.totalseat - booked;
			string status = (available > 0) ? "Available" : "Full";

			cout << "\nFlight Id   : " << f.flightid;
			cout << "\n Class      : " << f.classtype;
			cout << "\nFare        : " << f.fare;
			cout << "\nTotal seats : " << f.totalseat;
			cout << "\nBooked      : " << booked;
			cout << "\nAvailable   : " << available;
			cout << "\nStatus      : " << status << "\n";

			found_any = true;
		}
	}

	if (!found_any) {
		cout << "\nNo Flight Found For This Route On This Date\n";
	}

	flights.close();
	booking.close();
	int c;
	do
	{
		cout << "\n\n1. Admin Menu ";
		cout << "\n2. Main Menu ";
		cout << "\nEnter Choice 1 or 2 : ";
		cin >> c;
		if (c < 1 || c>2) {
			cout << "Invalid Input ";
		}
	} while (c < 1 || c>2);
	switch (c) {
	case 1:adminmenue();
		break;
	case 2:mainmenu();
		break;
	}
}
void flightreport() {
	int ch;
	cout << "\n\n====Flight Inventry Report====\n";
	do {
		cout << "1. Search By Flight ID \n";
		cout << "2. Search By City \n";
		cout << "Enter Choice (1 or 2) : ";
		cin >> ch;
		if (ch < 1 || ch>2) {
			cout << "Invalid Input \nEnter Again\n\n";
		}
	} while (ch < 1 || ch>2);
	switch (ch) {
	case 1: check_seat_for_date();
		break;
	case 2:search_flight_city_to_city();
		break;
	}
}
void pessengermenue() {
	system("color 03");
	int c;
	do {
		cout << "\n\n====Passenger Menu=====\n";
		cout << " 1. Book A Flight \n";
		cout << " 2. Cancel Booking \n";
		cout << " 3. View Flights \n";
		cout << " 4. My Report \n";
		cout << " 5. Main Menu \n";
		cout << " Enter Choice (1 to 5) : ";

		cin >> c;
		if (c < 1 || c>5) {
			cout << "\nInvalid Input \nEnter Again ";
		}
	} while (c < 1 || c>5);
	string name, id;
	switch (c) {
	case 1:
		cout << "\n\n====Booking Flight====\n";
		cin.ignore();
		cout << "Enter Your Name : ";
		getline(cin, name);
		cout << "Enter Your Id   : ";
		cin >> id;
		addpessenger(name, id);
		mainmenu();
		break;
	case 2:cout << "\n\n====Cancel Booking====\n";
		cout << "Enter Your Id           : ";
		cin.ignore();
		getline(cin, id);
		removepessenger(id);
		mainmenu();
		break;
	case 3:if (viewflight())
		mainmenu();
		break;
	case 4:myreport();
		mainmenu();
		break;
	case 5:mainmenu();
		break;
	}
}
void myreport() {

	ifstream passenger("pessenger.txt");
	ifstream booking("booking.txt");
	ifstream flights("flight.txt");

	string pline, pid, pname, yourid,id;
	booked b;
	flight f;
	float total;
	cout << "\n\n====My Report====\n";

	cout << "Enter Your Id     :";
	cin >> yourid;
	while (getline(passenger, pline)) {

		int pos = pline.find('|');
		if (pos == string::npos) continue;

		pid = pline.substr(0, pos);
		pname = pline.substr(pos + 1);
		if (yourid == pid) {
			if (pid == id)continue;
			cout << "\nPassenger id: " << pid;
			cout << "\nName: " << pname;
			cout << "\nBookings:\n";

			total = 0;
			bool found = false;

			booking.clear();
			booking.seekg(0);
			id = pid;

			while (booking >> b.flightid >> b.pessengerid >> b.date>>b.classtype) {

				if (b.pessengerid == pid) {

					flights.clear();
					flights.seekg(0);

					while (flights >> f.flightid >> f.fromcity >> f.tocity >> f.fare >> f.totalseat >> f.starttime >> f.endtime>>f.classtype) {
						if (f.flightid == b.flightid) {
							cout << "-> Date: " << b.date
								<< " | Flight: " << f.fromcity << " -> " << f.tocity
								<< " | Class : "<<f.classtype
								<< " | Fare: " << f.fare << endl;
							total += f.fare;
							found = true;
							break;
						}
					}
				}
			}

			if (!found) {
				cout << "No Bookings Found\n";
			}

			cout << "Total Money Spent: " << total << endl;
			cout << "\n";
		}
		else
			cout << "Passenger Not Found ";
	}
	passenger.close();
	booking.close();
	flights.close();
}
void admin() {
	int c;
	do
	{
		cout << "\n\n1. Admin Menu ";
		cout << "\n2. Main Menu ";
		cout << "\nEnter Choice 1 or 2 : ";
		cin >> c;
		if (c < 1 || c>2) {
			cout << "Invalid Input ";
		}
	} while (c < 1 || c>2);
	switch (c) {
	case 1:adminmenue();
		break;
	case 2:mainmenu();
		break;
	}
}
//                                         UPDATE PASSENGER RECORD
bool updatepessengername() {
	ifstream in("pessenger.txt");
	ofstream out("temp.txt");
	string  line,id,pname;
	passenger p;
	bool found = false;
	cout << "\nEnter Passenger ID to Update: ";
	cin >> p.pessengerid;
	cin.ignore();
	while (getline(in, line)) {
		int pos = line.find('|');
	  id = line.substr(0, pos);
		pname = line.substr(pos + 1);
		if (id == p.pessengerid) {
			found = true;
			
		}
		
	}
	if (found) {
		cout << "Enter New Name: ";
		getline(cin, pname);
		for (int i = 0; i < pname.length(); i++) {
			pname[i] = toupper(pname[i]);
		}

		out << id << "|" << pname << endl;
	}
	in.close();
	out.close();

	remove("pessenger.txt");
	rename("temp.txt", "pessenger.txt");

	if (found)
		cout << "\nPassenger record updated successfully!\n";
	else
		cout << "\nPassenger ID not found!\n";

	return found;
}

bool updatepessengerflightdate() {

	ifstream pfile("pessenger.txt");
	ifstream ffile("flight.txt");
	ifstream booking("booking.txt");
	ofstream temp("temp.txt");

	passenger p;
	flight f;
	booked b;

	string pid, newflight, newdate, line;
	bool passengerFound;
	bool flightFound = false;
	bool updated = false;
	do {
		passengerFound = false;
		cout << "\nEnter Passenger ID: ";
		cin >> pid;

		pfile.clear();
		pfile.seekg(0);

		while (getline(pfile, line)) {
			int pos = line.find('|');
			if (pos == string::npos) continue;
			p.pessengerid = line.substr(0, pos);
			if (p.pessengerid == pid) {
				passengerFound = true;
				break;
			}
		}
		if (!passengerFound)
			cout << "Invalid Passenger ID! Try again.\n";
	} while (!passengerFound);
	pfile.close();
	do {
		flightFound = false;
		cout << "Enter New Flight ID: ";
		cin >> newflight;
		ffile.clear();
		ffile.seekg(0);

		while (ffile >> f.flightid >> f.fromcity >> f.tocity
			>> f.fare >> f.totalseat
			>> f.starttime >> f.endtime >> f.classtype) {

			if (f.flightid == newflight) {
				flightFound = true;
				break;
			}
		}
		if (!flightFound)
			cout << "Invalid Flight ID! Try again.\n";
	} while (!flightFound);
	ffile.close();
	cout << "Enter New Travel Date (DD/MM/YYYY): ";
	cin >> newdate;
	booking.clear();
	booking.seekg(0);

	while (booking >> b.flightid >> b.pessengerid >> b.date >> b.classtype) {
		if (b.pessengerid == pid &&
			b.flightid == newflight &&
			b.date == newdate) {
			cout << "\nPassenger already booked on this date!\n";
			booking.close();
			temp.close();
			return false;
		}
	}
	ifstream book("booking.txt");
	while (book >> b.flightid >> b.pessengerid >> b.date >> b.classtype) {

		if ( b.pessengerid == pid) {
			b.flightid = newflight;
			b.date = newdate;
			updated = true;
			
		}
		temp << b.flightid << " "
			<< b.pessengerid << " "
			<< b.date << " "
			<< b.classtype << endl;
	}
	book.close();
	booking.close();
	temp.close();
	remove("booking.txt");
	rename("temp.txt", "booking.txt");
	if (updated)
		cout << "\nPassenger booking updated successfully!\n";
	else
		cout << "\nBooking not found!\n";

	return updated;
}


