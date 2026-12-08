#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <limits>
#include <algorithm>
#include <iomanip>

using namespace std;

int readInt(string message) {
    int value;
    while (true) {
        cout << message;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input! Please enter a whole number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double readDouble(string message) {
    double value;
    while (true) {
        cout << message;
        if (cin >> value && value > 0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid value! Enter a number greater than zero.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readText(string message) {
    string value;
    while (true) {
        cout << message;
        getline(cin, value);
        if (value.find_first_not_of(" \t") != string::npos)
            return value;
        cout << "This field is mandatory. Please try again.\n";
    }
}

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

    int getId() const { return routeId; }
    string getSource() const { return source; }
    string getDestination() const { return destination; }
    double getFare() const { return fare; }

    void setDetails(string src, string dest, double f) {
        source = src;
        destination = dest;
        fare = f;
    }

    void display() const {
        cout << "Route ID: " << routeId << "\n";
        cout << source << " -> " << destination << "\n";
        cout << "Fare: Rs. " << fixed << setprecision(2) << fare << "\n";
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

    int getScheduleId() 
    const {
         return scheduleId;
         }
    int getRouteId() 
    const {
         return routeId;
         }
    string getBusNumber() 
    const { 
        return busNumber; 
    }
    string getDepartureTime() 
    const { 
        return departureTime; 
    }
    int getTotalSeats() 
    const { 
        return totalSeats; 
    }
    int getBookedSeats()
     const {
         return bookedSeats; 
        }
    int getAvailableSeats() 
    const { 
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
        if (bookedSeats > 0) bookedSeats--;
    }

    bool updateDetails(string bus, string time, int seats) {
        if (seats < 1 || seats < bookedSeats) return false;
        busNumber = bus;
        departureTime = time;
        totalSeats = seats;
        return true;
    }

    void display() const {
        cout << "Schedule ID: " << scheduleId << " | Route ID: " << routeId << "\n";
        cout << "Bus: " << busNumber << " | Departure: " << departureTime << "\n";
        cout << "Available seats: " << getAvailableSeats() << "/" << totalSeats << "\n";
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

    int getTicketId() const { return ticketId; }
    int getScheduleId() const { return scheduleId; }
    string getName() const { return name; }
    int getSeatNumber() const { return seatNumber; }

    void display() const {
        cout << "Ticket ID: " << ticketId << " | Passenger: " << name << "\n";
        cout << "Schedule ID: " << scheduleId << " | Seat: " << seatNumber << "\n";
    }
};

class TransportSystem {
private:
    vector<Route> routes;
    vector<Schedule> schedules;
    vector<Passenger> passengers;
    int ticketCounter = 1;

    bool routeExists(int id) const {
        for (const Route &r : routes)
            if (r.getId() == id) return true;
        return false;
    }

    Route* findRoute(int id) {
        for (Route &r : routes)
            if (r.getId() == id) return &r;
        return nullptr;
    }

    Schedule* findSchedule(int id) {
        for (Schedule &s : schedules)
            if (s.getScheduleId() == id) return &s;
        return nullptr;
    }

    const Schedule* findSchedule(int id) const {
        for (const Schedule &s : schedules)
            if (s.getScheduleId() == id) return &s;
        return nullptr;
    }

    bool ticketExists(int id) const {
        for (const Passenger &p : passengers)
            if (p.getTicketId() == id) return true;
        return false;
    }

public:
    void addRoute(int id, string src, string dest, double fare) {
        if (id <= 0 || fare <= 0 || src.find_first_not_of(" \t") == string::npos ||
            dest.find_first_not_of(" \t") == string::npos) {
            cout << "Invalid route details. ID must be positive and fields cannot be blank.\n";
            return;
        }
        if (routeExists(id)) {
            cout << "Route ID already exists!\n";
            return;
        }
        routes.push_back(Route(id, src, dest, fare));
        cout << "Route added successfully.\n";
    }

    void showRoutes() const {
        if (routes.empty()) { cout << "No routes found.\n"; return; }
        for (const Route &r : routes) r.display();
    }

    void searchRoute(int id) const {
        for (const Route &r : routes) {
            if (r.getId() == id) { r.display(); return; }
        }
        cout << "Route not found!\n";
    }

    void modifyRoute(int id, string src, string dest, double fare) {
        Route *r = findRoute(id);
        if (r == nullptr) { cout << "Route not found!\n"; return; }
        if (src.find_first_not_of(" \t") == string::npos ||
            dest.find_first_not_of(" \t") == string::npos || fare <= 0) {
            cout << "Invalid route details. Update rejected.\n";
            return;
        }
        r->setDetails(src, dest, fare);
        cout << "Route updated successfully.\n";
    }

    void sortRoutes() {
        sort(routes.begin(), routes.end(), [](const Route &a, const Route &b) {
            return a.getId() < b.getId();
        });
        cout << "Routes sorted by Route ID.\n";
        showRoutes();
    }

    void addSchedule(int sId, int rId, string bus, string time, int seats) {
        if (sId <= 0 || rId <= 0 || seats <= 0 ||
            bus.find_first_not_of(" \t") == string::npos ||
            time.find_first_not_of(" \t") == string::npos) {
            cout << "Invalid schedule details. IDs and seats must be positive; fields cannot be blank.\n";
            return;
        }
        if (!routeExists(rId)) { cout << "Route ID does not exist!\n"; return; }
        if (findSchedule(sId) != nullptr) { cout << "Schedule ID already exists!\n"; return; }
        schedules.push_back(Schedule(sId, rId, bus, time, seats));
        cout << "Schedule added successfully.\n";
    }

    void showSchedules() const {
        if (schedules.empty()) { cout << "No schedules found.\n"; return; }
        for (const Schedule &s : schedules) s.display();
    }

    void searchSchedule(int id) const {
        const Schedule *s = findSchedule(id);
        if (s == nullptr) cout << "Schedule not found!\n";
        else s->display();
    }

    void modifySchedule(int id, string bus, string time, int seats) {
        Schedule *s = findSchedule(id);
        if (s == nullptr) { cout << "Schedule not found!\n"; return; }
        if (bus.find_first_not_of(" \t") == string::npos ||
            time.find_first_not_of(" \t") == string::npos || !s->updateDetails(bus, time, seats)) {
            cout << "Invalid update. Seats cannot be less than booked seats.\n";
            return;
        }
        cout << "Schedule updated successfully.\n";
    }

    void bookTicket(int sId, string name) {
        Schedule *sch = findSchedule(sId);
        if (sch == nullptr) { cout << "Schedule not found! Booking rejected.\n"; return; }
        if (name.find_first_not_of(" \t") == string::npos) {
            cout << "Passenger name is mandatory. Booking rejected.\n"; return;
        }
        if (!sch->bookSeat()) { cout << "Bus is full! No seats available.\n"; return; }

        int seatNo = 1;
        while (true) {
            bool used = false;
            for (const Passenger &p : passengers) {
                if (p.getScheduleId() == sId && p.getSeatNumber() == seatNo) {
                    used = true;
                    break;
                }
            }
            if (!used) break;
            seatNo++;
        }

        Passenger p(ticketCounter++, sId, name, seatNo);
        passengers.push_back(p);
        double fare = 0;
        for (const Route &r : routes)
            if (r.getId() == sch->getRouteId()) fare = r.getFare();

        cout << "Ticket booked successfully! Ticket ID: " << p.getTicketId()
             << " | Seat: " << seatNo << "\n";
        cout << "Ticket fare: Rs. " << fixed << setprecision(2) << fare << "\n";
    }

    void cancelTicket(int tId) {
        for (size_t i = 0; i < passengers.size(); i++) {
            if (passengers[i].getTicketId() == tId) {
                Schedule *sch = findSchedule(passengers[i].getScheduleId());
                if (sch != nullptr) sch->cancelSeat();
                passengers.erase(passengers.begin() + i);
                cout << "Ticket #" << tId << " cancelled. Seat availability restored.\n";
                return;
            }
        }
        cout << "Ticket not found!\n";
    }

    void searchTicket(int id) const {
        for (const Passenger &p : passengers) {
            if (p.getTicketId() == id) { p.display(); return; }
        }
        cout << "Ticket not found!\n";
    }

    void showPassengers() const {
        if (passengers.empty()) { cout << "No passengers booked. Report is empty.\n"; return; }
        for (const Passenger &p : passengers) p.display();
    }

    void showPassengersBySchedule(int sId) const {
       bool found = false;
        for (const Passenger &p : passengers) {
            if (p.getScheduleId() == sId) { p.display(); found = true; }
        }
        if (!found) cout << "No passengers found for this schedule.\n";
    }

    void showSummary() const {
        if (schedules.empty()) { cout << "No schedule summary available.\n"; return; }
        cout << "\n--- Schedule Passenger and Revenue Summary ---\n";
        for (const Schedule &s : schedules) {
            int count = 0;
            double fare = 0;
            for (const Passenger &p : passengers)
                if (p.getScheduleId() == s.getScheduleId()) count++;
            for (const Route &r : routes)
                if (r.getId() == s.getRouteId()) fare = r.getFare();
            cout << "Schedule " << s.getScheduleId() << ": Passengers = " << count
                 << ", Available seats = " << s.getAvailableSeats()
                 << ", Revenue = Rs. " << fixed << setprecision(2) << count * fare << "\n";
        }
    }

    void saveData() const {
        ofstream routeFile("routes.txt");
        ofstream scheduleFile("schedules.txt");
        ofstream passengerFile("passengers.txt");
        if (!routeFile || !scheduleFile || !passengerFile) {
            cout << "Error: Could not open one or more data files for writing.\n";
            return;
        }

        routeFile << routes.size() << "\n";
        for (const Route &r : routes)
            routeFile << r.getId() << "\n" << quoted(r.getSource()) << " "
                      << quoted(r.getDestination()) << " " << setprecision(17) << r.getFare() << "\n";

        scheduleFile << schedules.size() << "\n";
        for (const Schedule &s : schedules)
            scheduleFile << s.getScheduleId() << " " << s.getRouteId() << " "
                         << quoted(s.getBusNumber()) << " " << quoted(s.getDepartureTime()) << " "
                         << s.getTotalSeats() << " " << s.getBookedSeats() << "\n";

        passengerFile << ticketCounter << " " << passengers.size() << "\n";
        for (const Passenger &p : passengers)
            passengerFile << p.getTicketId() << " " << p.getScheduleId() << " "
                          << quoted(p.getName()) << " " << p.getSeatNumber() << "\n";

        if (!routeFile || !scheduleFile || !passengerFile)
            cout << "Error occurred while writing data files.\n";
        else
            cout << "Data saved successfully to routes.txt, schedules.txt and passengers.txt.\n";
    }

    void loadData() {
        ifstream routeFile("routes.txt");
        if (!routeFile) cout << "routes.txt not found. Starting with no saved routes.\n";
        else {
            int count;
            if (!(routeFile >> count) || count < 0) cout << "Invalid routes.txt format. Routes not loaded.\n";
            else {
                for (int i = 0; i < count; i++) {
                    int id; string src, dest; double fare;
                    if (!(routeFile >> id >> quoted(src) >> quoted(dest) >> fare)) {
                        cout << "Error reading routes.txt. Remaining routes skipped.\n"; break;
                    }
                    if (id > 0 && fare > 0 && !routeExists(id))
                        routes.push_back(Route(id, src, dest, fare));
                }
            }
        }

        ifstream scheduleFile("schedules.txt");
        if (!scheduleFile) cout << "schedules.txt not found. Starting with no saved schedules.\n";
        else {
            int count;
            if (!(scheduleFile >> count) || count < 0) cout << "Invalid schedules.txt format. Schedules not loaded.\n";
            else {
                for (int i = 0; i < count; i++) {
                    int id, rId, seats, booked; string bus, time;
                    if (!(scheduleFile >> id >> rId >> quoted(bus) >> quoted(time) >> seats >> booked)) {
                        cout << "Error reading schedules.txt. Remaining schedules skipped.\n"; break;
                    }
                    if (id > 0 && routeExists(rId) && seats > 0 && booked >= 0 && booked <= seats && findSchedule(id) == nullptr)
                        schedules.push_back(Schedule(id, rId, bus, time, seats, booked));
                }
            }
        }

        ifstream passengerFile("passengers.txt");
        if (!passengerFile) cout << "passengers.txt not found. Starting with no saved bookings.\n";
        else {
            int count, savedCounter;
            if (!(passengerFile >> savedCounter >> count) || count < 0) cout << "Invalid passengers.txt format. Passengers not loaded.\n";
            else {
                ticketCounter = max(1, savedCounter);
                for (int i = 0; i < count; i++) {
                    int tId, sId, seat; string name;
                    if (!(passengerFile >> tId >> sId >> quoted(name) >> seat)) {
                        cout << "Error reading passengers.txt. Remaining passengers skipped.\n"; break;
                    }
                    Schedule *sch = findSchedule(sId);
                    if (tId > 0 && sch != nullptr && seat > 0 && !ticketExists(tId))
                        passengers.push_back(Passenger(tId, sId, name, seat));
                }
                for (Schedule &s : schedules) {
                    int actual = 0;
                    for (const Passenger &p : passengers)
                        if (p.getScheduleId() == s.getScheduleId()) actual++;
                    if (actual != s.getBookedSeats()) {
                        while (s.getBookedSeats() > 0) s.cancelSeat();
                        for (int j = 0; j < actual; j++) s.bookSeat();
                    }
                }
            }
        }
        cout << "Saved data loading completed.\n";
    }
};

int main() {
    TransportSystem system;
    system.loadData();

    int choice;
    cout << "==========================================\n";
    cout << " PUBLIC TRANSPORT MANAGEMENT SYSTEM\n";
    cout << "==========================================\n";

    do {
        cout << "\n1. Add Route\n";
        cout << "2. Show Routes\n";
        cout << "3. Search Route\n";
        cout << "4. Modify Route\n";
        cout << "5. Add Schedule\n";
        cout << "6. Show Schedules\n";
        cout << "7. Search Schedule\n";
        cout << "8. Modify Schedule\n";
        cout << "9. Passenger Booking\n";
        cout << "10. Cancel Booking\n";
        cout << "11. Passenger Report\n";
        cout << "12. Search Ticket\n";
        cout << "13. Filter Passengers by Schedule\n";
        cout << "14. Schedule Summary and Revenue Report\n";
        cout << "15. Sort Routes by ID\n";
        cout << "16. Save Data\n";
        cout << "17. Exit\n";

        choice = readInt("Enter your choice: ");

        try {
            switch (choice) {
                case 1: {
                    int id = readInt("Enter Route ID: ");
                    string src = readText("Enter Source: ");
                    string dest = readText("Enter Destination: ");
                    double fare = readDouble("Enter Fare: ");
                    system.addRoute(id, src, dest, fare);
                    break;
                }
                
                case 2: 
                 system.showRoutes();
                  break;
                
                  case 3: 
                 system.searchRoute(readInt("Enter Route ID to search: ")); 
                 break;
                
                 case 4: {
                    int id = readInt("Enter Route ID to modify: ");
                    string src = readText("Enter new Source: ");
                    string dest = readText("Enter new Destination: ");
                    double fare = readDouble("Enter new Fare: ");
                    system.modifyRoute(id, src, dest, fare);
                    break;
                }
                case 5: {
                    int sId = readInt("Enter Schedule ID: ");
                    int rId = readInt("Enter Route ID: ");
                    string bus = readText("Enter Bus Number: ");
                    string time = readText("Enter Departure Time: ");
                    int seats = readInt("Enter Total Seats: ");
                    system.addSchedule(sId, rId, bus, time, seats);
                    break;
                }
                
                case 6:
                 system.showSchedules();
                  break;

                case 7: 
                 system.searchSchedule(readInt("Enter Schedule ID to search: ")); 
                 break;

                case 8: {
                    int id = readInt("Enter Schedule ID to modify: ");
                    string bus = readText("Enter new Bus Number: ");
                    string time = readText("Enter new Departure Time: ");
                    int seats = readInt("Enter new Total Seats: ");
                    system.modifySchedule(id, bus, time, seats);
                    break;
                }
                case 9: {
                    int sId = readInt("Enter Schedule ID: ");
                    string name = readText("Enter Passenger Name: ");
                    system.bookTicket(sId, name);
                    break;
                }
                case 10:
                 system.cancelTicket(readInt("Enter Ticket ID to cancel: ")); 
                 break;

                case 11:
                 system.showPassengers(); 
                 break;
                case 12: 
                system.searchTicket(readInt("Enter Ticket ID to search: ")); 
                break;
                case 13: 
                system.showPassengersBySchedule(readInt("Enter Schedule ID: ")); 
                break;
                case 14: 
                system.showSummary(); 
                break;
                case 15: 
                system.sortRoutes(); 
                break;
                case 16: 
                system.saveData(); break;

                case 17:
                    system.saveData();
                    cout << "Exiting program.\n";
                    break;
                default: cout << "Invalid menu choice! Please select 1 to 17.\n";
            }
        } catch (const exception &e) {
            cout << "Operation error: " << e.what() << "\n";
        }
    } while (choice != 17);

    return 0;
}
