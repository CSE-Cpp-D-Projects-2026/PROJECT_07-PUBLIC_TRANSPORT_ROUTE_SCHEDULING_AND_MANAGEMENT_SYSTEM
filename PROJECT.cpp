#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include<limits>

using namespace std;

class Route {
private:
    int routeId;
    string source;
    string destination;
    double fare;

public:
    Route(int id, string src, string dest, double f) {
        routeId = id;
        source = src;
        destination = dest;
        fare = f;
    }

    int getId() { 
        return routeId;
     }
    string getSource() {
         return source;
         }
    string getDestination() {
         return destination;
         }
    double getFare() { 
        return fare;
     }

    void display() {
        cout << "Route " << routeId << endl;
        cout<< source << " -> " << destination<<endl;
          cout<< " | Fare: " << fare << endl;
    }
};

class Schedule {
private:
    int scheduleId;
    int routeId;
    string busNumber;
    string departureTime;
    int totalSeats;
    int bookedSeats;

public:
    Schedule(int sId, int rId, string bus, string time, int seats, int booked = 0) {
        scheduleId = sId;
        routeId = rId;
        busNumber = bus;
        departureTime = time;
        totalSeats = seats;
        bookedSeats = booked;
    }

    int getScheduleId() { 
        return scheduleId;
     }
    int getRouteId() { 
        return routeId; 
    }
    string getBusNumber() {
         return busNumber; 
        }
    string getDepartureTime() {
         return departureTime;
         }
    int getTotalSeats() {
         return totalSeats;
         }
    int getBookedSeats() {
         return bookedSeats; 
        }

    int getAvailableSeats() {
        return totalSeats - bookedSeats;
    }

    bool bookSeat() {
        if (bookedSeats < totalSeats) {
            bookedSeats++;
            return true;
        }
        return false;
    }

    void cancelSeat() {
        if (bookedSeats > 0) {
            bookedSeats--;
        }
    }

    void display() {
        cout << "Schedule " << scheduleId <<endl;
        cout<< " Route " << routeId<<endl;
       cout<< " Bus: " << busNumber << "||  Time: " << departureTime<<endl;
       cout<< " | Available Seats: " << getAvailableSeats() << "/" << totalSeats << endl;
    }
};

class Passenger {
private:
    int ticketId;
    int scheduleId;
    string name;
    int seatNumber;

public:
    Passenger(int tId, int sId, string pName, int seat) {
        ticketId = tId;
        scheduleId = sId;
        name = pName;
        seatNumber = seat;
    }

    int getTicketId() { 
        return ticketId;
     }
    
    int getScheduleId() {
         return scheduleId;
     }
    string getName() {
         return name;
     }
    int getSeatNumber() { 
        return seatNumber;
     }

    void display() {
        cout <<" Ticket <<#" << ticketId <<endl;
        cout<< " Passenger: " << name<<endl; 
        cout<< " Schedule: " << scheduleId <<endl;
        cout<< " Seat: " << seatNumber << endl;
    }
};

class TransportSystem {
  private:
    vector<Route> routes;
    vector<Schedule> schedules;
    vector<Passenger> passengers;
    int ticketCounter = 1;

    bool routeExists(int id) {
        for (int i = 0; i < (int)routes.size(); i++) {
            if (routes[i].getId() == id) return true;
        }
        return false;
    }

    Schedule* findSchedule(int id) {
        for (int i = 0; i < (int)schedules.size(); i++) {
            if (schedules[i].getScheduleId() == id) return &schedules[i];
        }
        return nullptr;
    }

public:
    void addRoute(int id, string src, string dest, double fare) {
        if (routeExists(id)) {
            cout << "Route ID already exists!\n";
            return;
        }
        routes.push_back(Route(id, src, dest, fare));
        cout << "Route added.\n";
    }

    void showRoutes() {
        if (routes.empty()) {
            cout << "No routes found.\n";
            return;
        }
        for (int i = 0; i < (int)routes.size(); i++) {
            routes[i].display();
        }
    }

    void addSchedule(int sId, int rId, string bus, string time, int seats) {
        if (!routeExists(rId)) {
            cout << "Route ID does not exist!\n";
            return;
        }
        if (findSchedule(sId) != nullptr) {
            cout << "Schedule ID already exists!\n";
            return;
        }
        schedules.push_back(Schedule(sId, rId, bus, time, seats));
        cout << "Schedule added.\n";
    }

    void showSchedules() {
        if (schedules.empty()) {
            cout << "No schedules found.\n";
            return;
        }
        for (int i = 0; i < (int)schedules.size(); i++) {
            schedules[i].display();
        }
    }

    void bookTicket(int sId, string name) {
        Schedule* sch = findSchedule(sId);
        if (sch == nullptr) {
            cout << "Schedule not found!\n";
            return;
        }
        if (!sch->bookSeat()) {
            cout << "Bus is full! No seats available.\n";
            return;
        }

        int totalBooked = 0;
        for (int i = 0; i < (int)passengers.size(); i++) {
            if (passengers[i].getScheduleId() == sId) totalBooked++;
        }
        int seatNo = totalBooked + 1;

        Passenger p(ticketCounter++, sId, name, seatNo);
        passengers.push_back(p);
        cout << "Ticket booked! Your Ticket ID is " << p.getTicketId()
             << " and Seat Number is " << seatNo << ".\n";
    }

    void cancelTicket(int tId) {
        for (int i = 0; i < (int)passengers.size(); i++) {
            if (passengers[i].getTicketId() == tId) {
                Schedule* sch = findSchedule(passengers[i].getScheduleId());
                if (sch != nullptr) {
                    sch->cancelSeat();
                }
                passengers.erase(passengers.begin() + i);
                cout << "Ticket #" << tId << " cancelled.\n";
                return;
            }
        }
        cout << "Ticket not found!\n";
    }

    void showPassengers() {
        if (passengers.empty()) {
            cout << "No passengers booked.\n";
            return;
        }
        for (int i = 0; i < (int)passengers.size(); i++) {
            passengers[i].display();
        }
    }

    void saveData() {
        ofstream routeFile("routes.txt");
        if (routeFile.is_open()) {
            routeFile << routes.size() << endl;
            for (int i = 0; i < (int)routes.size(); i++) {
                routeFile << routes[i].getId() << endl;
                routeFile << routes[i].getSource() << endl;
                routeFile << routes[i].getDestination() << endl;
                routeFile << routes[i].getFare() << endl;
            }
            routeFile.close();
        } else {
            cout << "Could not open routes.txt for writing.\n";
        }

        ofstream scheduleFile("schedules.txt");
        if (scheduleFile.is_open()) {
            scheduleFile << schedules.size() << endl;
            for (int i = 0; i < (int)schedules.size(); i++) {
                scheduleFile << schedules[i].getScheduleId() << endl;
                scheduleFile << schedules[i].getRouteId() << endl;
                scheduleFile << schedules[i].getBusNumber() << endl;
                scheduleFile << schedules[i].getDepartureTime() << endl;
                scheduleFile << schedules[i].getTotalSeats() << endl;
                scheduleFile << schedules[i].getBookedSeats() << endl;
            }
            scheduleFile.close();
        } else {
            cout << "Could not open schedules.txt for writing.\n";
        }

        ofstream passengerFile("passengers.txt");
        if (passengerFile.is_open()) {
            passengerFile << ticketCounter << " " << passengers.size() << endl;
            for (int i = 0; i < (int)passengers.size(); i++) {
                passengerFile << passengers[i].getTicketId() << endl;
                passengerFile << passengers[i].getScheduleId() << endl;
                passengerFile << passengers[i].getName() << endl;
                passengerFile << passengers[i].getSeatNumber() << endl;
            }
            passengerFile.close();
        } else {
            cout << "Could not open passengers.txt for writing.\n";
        }

        cout << "Data saved to routes.txt, schedules.txt, and passengers.txt.\n";
    }

    void loadData() {
        ifstream routeFile("routes.txt");
        if (!routeFile.is_open()) {
            cout << "routes.txt not found. Starting fresh.\n";
           addRoute(1, "CityCenter", "Airport", 50.0);
        } else {
            int count = 0;
            routeFile >> count;
            routeFile.ignore();
            for (int i = 0; i < count; i++) {
                int id;
                string src, dest;
                double fare;
                if (!(routeFile >> id)) break;
                routeFile.ignore();
                getline(routeFile, src);
                getline(routeFile, dest);
                routeFile >> fare;
                routeFile.ignore();
                routes.push_back(Route(id, src, dest, fare));
            }
            routeFile.close();
        }

        ifstream scheduleFile("schedules.txt");
        if (!scheduleFile.is_open()) {
            cout << "schedules.txt not found. Starting fresh.\n";
            addSchedule(101, 1, "BUS-12", "09:00AM", 30);
        } else {
            int count = 0;
            scheduleFile >> count;
            scheduleFile.ignore();
            for (int i = 0; i < count; i++) {
                int sId, rId, seats, booked;
                string bus, time;
                if (!(scheduleFile >> sId >> rId)) break;
                scheduleFile.ignore();
                getline(scheduleFile, bus);
                getline(scheduleFile, time);
                scheduleFile >> seats >> booked;
                scheduleFile.ignore();
                schedules.push_back(Schedule(sId, rId, bus, time, seats, booked));
            }
            scheduleFile.close();
        }

        ifstream passengerFile("passengers.txt");
        if (!passengerFile.is_open()) {
            cout << "passengers.txt not found. Starting fresh.\n";
        } else {
            int count = 0;
            passengerFile >> ticketCounter >> count;
            passengerFile.ignore();
            for (int i = 0; i < count; i++) {
                int tId, sId, seat;
                string name;
                if (!(passengerFile >> tId >> sId)) break;
                passengerFile.ignore();
                getline(passengerFile, name);
                passengerFile >> seat;
                passengerFile.ignore();
                passengers.push_back(Passenger(tId, sId, name, seat));
            }
            passengerFile.close();
        }
    }
 };


int main(){ 
    int choice;
    TransportSystem system;
      cout<<"=========================================="<<endl;
      cout<<"TRANSPORT MANAGEMENT SYSTEM"<<endl;
      cout<<"=========================================="<<endl;
      
   do {
      cout<<"1.Add Route"<<endl;
       cout<<"2.Show Routes"<<endl;
       cout<<"3.Add Schedule"<<endl;
       cout<<"4.Show Schedule"<<endl;
       cout<<"5.Passenger Booking"<<endl;
       cout<<"6.Cancel booking "<<endl;
       cout<<"7.Show Reports"<<endl;
       cout<<"8.EXIT"<<endl;
       cout<<"\nEnter your choice"<<endl;
       if (!(cin >> choice)) {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    choice = 0;
    cout << "Invalid input! Please enter a number.\n";
}

       switch(choice){
        case 1:{
            cout<<"Add Routes\n"<<endl;
            int id;
            string src, dest;
            double fare;
            cout << "Enter Route ID: ";
            cin >> id;
            cout << "Enter Source: ";
            cin >> src;
            cout << "Enter Destination: ";
            cin >> dest;
            cout << "Enter Fare: "; 
            cin >> fare;
            system.addRoute(id, src, dest, fare);
            }
        break;
        case 2:{
             cout<<"Show Routes Routes"<<endl;
              system.showRoutes();    
                   
            }
            break;
        case 3:
        {
         cout<<"Add Schedules\n"<<endl;
          
            int sId, rId, seats;
            string bus, time;
            cout << "Enter Schedule ID: "; cin >> sId;
            cout << "Enter Route ID: "; cin >> rId;
            cout << "Enter Bus Number: "; cin >> bus;
            cout << "Enter Departure Time: "; cin >> time;
            cout << "Enter Total Seats: "; cin >> seats;
            system.addSchedule(sId, rId, bus, time, seats);
        }
        break;
        case 4:{
          cout<<"Show schedule\n"<<endl;
            system.showSchedules();
        }
        break;
        case 5:{
           cout<<"Selected Passenger Booking\n"<<endl;
            int sId;
            string name;
            cout << "Enter Schedule ID: "; cin >> sId;
            cout << "Enter Passenger Name: "; cin >> name;
            system.bookTicket(sId, name);
        }
        break;
        case 6:{
           cout<<"Selected cancel booking\n"<<endl;
           int tId;
            cout << "Enter Ticket ID to cancel: "; cin >> tId;
            system.cancelTicket(tId);
         }
          break;
        case 7:{
          cout<<"Show passenger Reports"<<endl;
          system.showPassengers();        
        }
          break;

          case 8:
          {
             cout<<"Exiting...."<<endl;
            system.saveData();
            break;
          }
        break;

        default : 
           cout<<"INVALID"<<endl;
        
    }

       }while(choice != 8);
    return 0;
}