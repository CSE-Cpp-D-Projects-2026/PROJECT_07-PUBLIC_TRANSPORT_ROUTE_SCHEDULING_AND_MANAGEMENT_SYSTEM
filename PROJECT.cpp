#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <limits>
#include <algorithm>
#include <iomanip>
#include <map>
#include <set>
#include <list>
#include <queue>
#include <stack>
#include <cstring>
#include <cmath>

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

double readNonNegativeDouble(string message) {
    double value;
    while (true) {
        cout << message;
        if (cin >> value && isfinite(value) && value >= 0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid value! Enter zero or a positive number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

bool validDate(string date) {
    if (date.size() != 10 || date[4] != '-' || date[7] != '-') return false;
    for (int i = 0; i < 10; i++)
    if (i != 4 && i != 7 && !isdigit(static_cast<unsigned char>(date[i]))) return false;
    int month = stoi(date.substr(5, 2));
    int day = stoi(date.substr(8, 2));
    int year = stoi(date.substr(0, 4));
    if (year < 1900 || month < 1 || month > 12) return false;
    int days[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    bool leap = (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0));
    if (leap) days[1] = 29;
    return day >= 1 && day <= days[month - 1];
}

double readDouble(string message) {
    double value;
    while (true) {
        cout << message;
        if (cin >> value && isfinite(value) && value > 0) {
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

    int getId() const { return routeId;
    }
    string getSource() const { return source;
    }
    string getDestination() const { return destination;
    }
    double getFare() const { return fare;
    }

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

    int getTicketId() const { return ticketId;
    }
    int getScheduleId() const { return scheduleId;
    }
    string getName() const { return name;
    }
    int getSeatNumber() const { return seatNumber;
    }

    void display() const {
        cout << "Ticket ID: " << ticketId << " | Passenger: " << name << "\n";
        cout << "Schedule ID: " << scheduleId << " | Seat: " << seatNumber << "\n";
    }
};

class Stop {
    private:
    int routeId;
    string stopName;
    int stopOrder;
    double distanceFromPrevious;
    public:
    Stop(int rId, string name, int order, double distance) : routeId(rId), stopName(name), stopOrder(order), distanceFromPrevious(distance) {}
    int getRouteId() const { return routeId;
    }
    int getStopOrder() const { return stopOrder;
    }
    string getStopName() const { return stopName;
    }
    double getDistance() const { return distanceFromPrevious;
    }
    void display() const { cout << "Route ID: " << routeId << " | Stop " << stopOrder << ": " << stopName << " | Distance from previous: " << distanceFromPrevious << " km\n";
    }
};

class Vehicle {
    private:
    int vehicleId;
    string busNumber;
    int capacity;
    string availability;
    string permitStatus;
    public:
    Vehicle(int id, string bus, int seats, string available, string permit) : vehicleId(id), busNumber(bus), capacity(seats), availability(available), permitStatus(permit) {}
    int getId() const { return vehicleId;
    }
    int getCapacity() const { return capacity;
    }
    string getAvailability() const { return availability;
    }
    string getPermitStatus() const { return permitStatus;
    }
    string getBusNumber() const { return busNumber;
    }
    void setAvailability(string value) { availability = value;
    }
    void setDetails(string bus, int seats, string permit) { busNumber = bus;
        capacity = seats;
        permitStatus = permit;
    }
    void display() const { cout << "Vehicle ID: " << vehicleId << " | Bus: " << busNumber << " | Capacity: " << capacity << " | Availability: " << availability << " | Permit: " << permitStatus << "\n";
    }
};

class Driver {
    private:
    int driverId;
    string name;
    string licenseNumber;
    string permitStatus;
    string availability;
    public:
    Driver(int id, string n, string license, string permit, string available) : driverId(id), name(n), licenseNumber(license), permitStatus(permit), availability(available) {}
    int getId() const { return driverId;
    }
    string getPermitStatus() const { return permitStatus;
    }
    string getAvailability() const { return availability;
    }
    string getName() const { return name;
    }
    string getLicenseNumber() const { return licenseNumber;
    }
    void setAvailability(string value) { availability = value;
    }
    void setDetails(string n, string license, string permit) { name = n;
        licenseNumber = license;
        permitStatus = permit;
    }
    void display() const { cout << "Driver ID: " << driverId << " | Name: " << name << " | License: " << licenseNumber << " | Permit: " << permitStatus << " | Availability: " << availability << "\n";
    }
};

class TripRecord {
    private:
    int tripId, scheduleId, vehicleId, driverId, passengerCount;
    string date, status;
    public:
    TripRecord(int id, int sId, string d, int vId, int drId) : tripId(id), scheduleId(sId), vehicleId(vId), driverId(drId), passengerCount(0), date(d), status("Scheduled") {}
    int getId() const { return tripId;
    }
    int getScheduleId() const { return scheduleId;
    }
    int getVehicleId() const { return vehicleId;
    }
    int getDriverId() const { return driverId;
    }
    int getPassengerCount() const { return passengerCount;
    }
    string getStatus() const { return status;
    }
    string getDate() const { return date;
    }
    void setStatus(string value) { status = value;
    }
    void complete(int count) { passengerCount = count;
        status = "Completed";
    }
    void restoreState(string value, int count) { status = value;
        passengerCount = count;
    }
    void display() const { cout << "Trip ID: " << tripId << " | Schedule ID: " << scheduleId << " | Date: " << date << " | Vehicle ID: " << vehicleId << " | Driver ID: " << driverId << " | Status: " << status << " | Passengers: " << passengerCount << "\n";
    }
};

class TransportSystem {
    private:
    vector<Route> routes;
    vector<Schedule> schedules;
    vector<Passenger> passengers;
    int ticketCounter = 1;
    vector<Stop> stops;
    vector<Vehicle> vehicles;
    vector<Driver> drivers;
    vector<TripRecord> trips;
    map<int, double> payments;
    set<int> completedSchedules;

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
        if (id <= 0 || !isfinite(fare) || fare <= 0 || src.find_first_not_of(" \t") == string::npos ||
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
        if (routes.empty()) { cout << "No routes found.\n";
            return;
        }
        for (const Route &r : routes) r.display();
    }

    void searchRoute(int id) const {
        for (const Route &r : routes) {
            if (r.getId() == id) { r.display();
                return;
            }
        }
        cout << "Route not found!\n";
    }

    void modifyRoute(int id, string src, string dest, double fare) {
        Route *r = findRoute(id);
        if (r == nullptr) { cout << "Route not found!\n";
            return;
        }
        if (src.find_first_not_of(" \t") == string::npos ||
        dest.find_first_not_of(" \t") == string::npos || !isfinite(fare) || fare <= 0) {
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

    void sortRoutesByField(int field) {
        if (field < 1 || field > 4) {
            cout << "Invalid sorting field.\n";
            return;
        }
        if (field == 1)
        sort(routes.begin(), routes.end(), [](const Route &a, const Route &b) { return a.getId() < b.getId();
        });
        else if (field == 2)
        sort(routes.begin(), routes.end(), [](const Route &a, const Route &b) { return a.getSource() < b.getSource();
        });
        else if (field == 3)
        sort(routes.begin(), routes.end(), [](const Route &a, const Route &b) { return a.getDestination() < b.getDestination();
        });
        else
        sort(routes.begin(), routes.end(), [](const Route &a, const Route &b) { return a.getFare() < b.getFare();
        });
        cout << "Routes sorted successfully.\n";
        showRoutes();
    }

    void addSchedule(int sId, int rId, string bus, string time, int seats) {
        if (sId <= 0 || rId <= 0 || seats <= 0 ||
        bus.find_first_not_of(" \t") == string::npos ||
        time.find_first_not_of(" \t") == string::npos) {
            cout << "Invalid schedule details. IDs and seats must be positive; fields cannot be blank.\n";
            return;
        }
        if (!routeExists(rId)) { cout << "Route ID does not exist!\n";
            return;
        }
        if (findSchedule(sId) != nullptr) { cout << "Schedule ID already exists!\n";
            return;
        }
        schedules.push_back(Schedule(sId, rId, bus, time, seats));
        cout << "Schedule added successfully.\n";
    }

    void showSchedules() const {
        if (schedules.empty()) { cout << "No schedules found.\n";
            return;
        }
        for (const Schedule &s : schedules) s.display();
    }

    void searchSchedule(int id) const {
        const Schedule *s = findSchedule(id);
        if (s == nullptr) cout << "Schedule not found!\n";
        else s->display();
    }

    void modifySchedule(int id, string bus, string time, int seats) {
        Schedule *s = findSchedule(id);
        if (s == nullptr) { cout << "Schedule not found!\n";
            return;
        }
        if (bus.find_first_not_of(" \t") == string::npos ||
        time.find_first_not_of(" \t") == string::npos || !s->updateDetails(bus, time, seats)) {
            cout << "Invalid update. Seats cannot be less than booked seats.\n";
            return;
        }
        cout << "Schedule updated successfully.\n";
    }

    void bookTicket(int sId, string name) {
        Schedule *sch = findSchedule(sId);
        if (sch == nullptr) { cout << "Schedule not found! Booking rejected.\n";
            return;
        }
        if (name.find_first_not_of(" \t") == string::npos) {
            cout << "Passenger name is mandatory. Booking rejected.\n";
            return;
        }
        if (!sch->bookSeat()) { cout << "Bus is full! No seats available.\n";
            return;
        }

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
                if (sch != nullptr) {
                    for (const TripRecord &t : trips) {
                        if (t.getScheduleId() == sch->getScheduleId() && t.getStatus() == "Completed") {
                            cout << "Completed trip bookings cannot be cancelled.\n";
                            return;
                        }
                    }
                    sch->cancelSeat();
                }
                payments.erase(tId);
                passengers.erase(passengers.begin() + i);
                cout << "Ticket #" << tId << " cancelled. Seat availability restored.\n";
                return;
            }
        }
        cout << "Ticket not found!\n";
    }

    void searchTicket(int id) const {
        for (const Passenger &p : passengers) {
            if (p.getTicketId() == id) { p.display();
                return;
            }
        }
        cout << "Ticket not found!\n";
    }

    void showPassengers() const {
        if (passengers.empty()) { cout << "No passengers booked. Report is empty.\n";
            return;
        }
        for (const Passenger &p : passengers) p.display();
    }

    void showPassengersBySchedule(int sId) const {
        bool found = false;
        for (const Passenger &p : passengers) {
            if (p.getScheduleId() == sId) { p.display();
                found = true;
            }
        }
        if (!found) cout << "No passengers found for this schedule.\n";
    }

    void showSummary() const {
        if (schedules.empty()) { cout << "No schedule summary available.\n";
            return;
        }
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

    bool vehicleExists(int id) const { for (const Vehicle &v : vehicles) if (v.getId() == id) return true;
        return false;
    }
    bool driverExists(int id) const { for (const Driver &d : drivers) if (d.getId() == id) return true;
        return false;
    }
    bool tripExists(int id) const { for (const TripRecord &t : trips) if (t.getId() == id) return true;
        return false;
    }

    void addStop(int rId, string name, int order, double distance) {
        if (!routeExists(rId) || name.find_first_not_of(" \t") == string::npos || order <= 0 || !isfinite(distance) || distance < 0) { cout << "Invalid stop details or unknown Route ID.\n";
            return;
        }
        for (const Stop &s : stops) if (s.getRouteId() == rId && s.getStopOrder() == order) { cout << "Stop order already exists for this route!\n";
            return;
        }
        stops.push_back(Stop(rId, name, order, distance));
        sort(stops.begin(), stops.end(), [](const Stop &a, const Stop &b) { return a.getRouteId() == b.getRouteId() ? a.getStopOrder() < b.getStopOrder() : a.getRouteId() < b.getRouteId();
        });
        cout << "Stop added successfully.\n";
    }
    void showStops(int rId) const {
        bool found = false;
        for (const Stop &s : stops) 
         if (s.getRouteId() == rId) { 
            s.display();
            found = true;
        }
        if (!found) cout << "No stops found for this route.\n";
    }
    void addVehicle(int id, string bus, int capacity, string permit) {
        if (id <= 0 || capacity <= 0 || bus.find_first_not_of(" \t") == string::npos || (permit != "Valid" && permit != "Expired" && permit != "Pending")) { 
            cout << "Invalid vehicle details or permit status.\n";
            return;
        }
        if (vehicleExists(id)) { 
            cout << "Vehicle ID already exists!\n";
            return;
        }
        vehicles.push_back(Vehicle(id, bus, capacity, "Available", permit));
        cout << "Vehicle added successfully.\n";
    }
    void showVehicles() const { if (vehicles.empty()) { cout << "No vehicles found.\n";
            return;
        } for (const Vehicle &v : vehicles) v.display();
    }
    void addDriver(int id, string name, string license, string permit) {
        if (id <= 0 || name.find_first_not_of(" \t") == string::npos || license.find_first_not_of(" \t") == string::npos || ((permit != "Valid" && permit != "Expired" && permit != "Pending"))) { cout << "Invalid driver details or permit status.\n";
            return;
        }
        if (driverExists(id)) { cout << "Driver ID already exists!\n";
            return;
        }
        drivers.push_back(Driver(id, name, license, permit, "Available"));
        cout << "Driver added successfully.\n";
    }
    void showDrivers() const { if (drivers.empty()) { cout << "No drivers found.\n";
            return;
        } for (const Driver &d : drivers) d.display();
    }
    void scheduleTrip(int id, int sId, string date, int vId, int dId) {
        if (id <= 0 || !validDate(date) || tripExists(id)) { cout << "Invalid or duplicate trip details.\n";
            return;
        }
        Schedule *sch = findSchedule(sId);
        if (!sch || !vehicleExists(vId) || !driverExists(dId)) { cout << "Unknown schedule, vehicle or driver ID. Trip rejected.\n";
            return;
        }
        Vehicle *vehicle = nullptr;
        Driver *driver = nullptr;
        for (Vehicle &v : vehicles) if (v.getId() == vId) vehicle = &v;
        for (Driver &d : drivers) if (d.getId() == dId) driver = &d;
        if (vehicle->getAvailability() != "Available" || driver->getAvailability() != "Available" || vehicle->getPermitStatus() != "Valid" || driver->getPermitStatus() != "Valid") { cout << "Vehicle/driver is unavailable or permit is not valid.\n";
            return;
        }
        for (const TripRecord &old : trips) {
            if (old.getDate() == date && old.getStatus() == "Scheduled" &&
            (old.getVehicleId() == vId || old.getDriverId() == dId)) {
                cout << "Vehicle or driver already has a scheduled trip on this date.\n";
                return;
            }
        }
        if (vehicle->getCapacity() < sch->getTotalSeats()) { cout << "Vehicle capacity is less than schedule capacity.\n";
            return;
        }
        trips.push_back(TripRecord(id, sId, date, vId, dId));
        vehicle->setAvailability("Assigned");
        driver->setAvailability("Assigned");
        cout << "Trip scheduled successfully.\n";
    }
    void searchVehicle(int id) const {
        for (const Vehicle &v : vehicles) if (v.getId() == id) { v.display();
            return;
        }
        cout << "Vehicle not found!\n";
    }
    void updateVehicle(int id, string bus, int capacity, string permit, string availability) {
        for (Vehicle &v : vehicles) if (v.getId() == id) {
            if (bus.empty() || capacity <= 0 || (permit != "Valid" && permit != "Expired" && permit != "Pending") || (availability != "Available" && availability != "Assigned" && availability != "Unavailable")) { cout << "Invalid vehicle update.\n";
                return;
            }
            v.setDetails(bus, capacity, permit);
            v.setAvailability(availability);
            cout << "Vehicle updated successfully.\n";
            return;
        }
        cout << "Vehicle not found!\n";
    }
    void searchDriver(int id) const {
        for (const Driver &d : drivers) if (d.getId() == id) { d.display();
            return;
        }
        cout << "Driver not found!\n";
    }
    void updateDriver(int id, string name, string license, string permit, string availability) {
        for (Driver &d : drivers) if (d.getId() == id) {
            if (name.empty() || license.empty() || (permit != "Valid" && permit != "Expired" && permit != "Pending") || (availability != "Available" && availability != "Assigned" && availability != "Unavailable")) { cout << "Invalid driver update.\n";
                return;
            }
            d.setDetails(name, license, permit);
            d.setAvailability(availability);
            cout << "Driver updated successfully.\n";
            return;
        }
        cout << "Driver not found!\n";
    }
    void searchTrip(int id) const {
        for (const TripRecord &t : trips) if (t.getId() == id) { t.display();
            return;
        }
        cout << "Trip not found!\n";
    }
    void showOverdueTrips(string today) const {
        if (!validDate(today)) { cout << "Enter date in YYYY-MM-DD format.\n";
            return;
        }
        bool found = false;
        for (const TripRecord &t : trips) if (t.getStatus() == "Scheduled" && t.getDate() < today) { t.display();
            found = true;
        }
        if (!found) cout << "No overdue trips found.\n";
    }
    void showTrips() const { if (trips.empty()) { cout << "No trips found.\n";
            return;
        } for (const TripRecord &t : trips) t.display();
    }
    void completeTrip(int id) {
        for (TripRecord &t : trips) if (t.getId() == id) {
            if (t.getStatus() != "Scheduled") { cout << "Invalid trip status transition.\n";
                return;
            }
            int count = 0;
            for (const Passenger &p : passengers) if (p.getScheduleId() == t.getScheduleId()) count++;
            t.complete(count);
            completedSchedules.insert(t.getScheduleId());
            for (Vehicle &v : vehicles) if (v.getId() == t.getVehicleId()) v.setAvailability("Available");
            for (Driver &d : drivers) if (d.getId() == t.getDriverId()) d.setAvailability("Available");
            cout << "Trip completed. Passenger count recorded: " << count << "\n";
            return;
        }
        cout << "Trip not found!\n";
    }
    double getTicketFare(int tId) const {
        for (const Passenger &p : passengers) if (p.getTicketId() == tId) {
            const Schedule *sch = findSchedule(p.getScheduleId());
            if (!sch) return 0;
            for (const Route &r : routes) if (r.getId() == sch->getRouteId()) return r.getFare();
        }
        return 0;
    }
    void recordPayment(int tId, double amount) {
        double fare = getTicketFare(tId);
        if (fare <= 0) { cout << "Ticket not found!\n";
            return;
        }
        if (!isfinite(amount) || amount <= 0 || payments[tId] + amount > fare) { cout << "Invalid payment amount. Payment rejected.\n";
            return;
        }
        payments[tId] += amount;
        cout << "Payment recorded. Paid: Rs. " << payments[tId] << " | Outstanding: Rs. " << fare - payments[tId] << "\n";
    }
    void showPaymentReport() const {
        if (passengers.empty()) { 
            cout << "No bookings available for payment report.\n";
            return;
        }
        for (const Passenger &p : passengers) { double fare = getTicketFare(p.getTicketId()), paid = 0;
            auto it = payments.find(p.getTicketId());
            if (it != payments.end()) paid = it->second;
            cout << "Ticket " << p.getTicketId() << " | Fare: Rs. " << fare << " | Paid: Rs. " << paid << " | Outstanding: Rs. " << fare-paid << "\n";
        }
    }
    void showOccupancyReport() const {
        if (schedules.empty()) { cout << "No schedules available for occupancy report.\n";
            return;
        }
        for (const Schedule &s : schedules) { double percent = s.getTotalSeats() ? 100.0 * s.getBookedSeats() / s.getTotalSeats() : 0;
            cout << "Schedule " << s.getScheduleId() << " | Occupancy: " << fixed << setprecision(2) << percent << "%\n";
        }
    }
    void showTripsByDate(string date) const {
        bool found = false;
        for (const TripRecord &t : trips) if (t.getDate() == date) { t.display();
            found = true;
        }
        if (!found) cout << "No trips found for the requested date.\n";
    }
    void showPendingTrips() const {
        bool found = false;
        for (const TripRecord &t : trips) if (t.getStatus() == "Scheduled") { t.display();
            found = true;
        }
        if (!found) cout << "No pending trips found.\n";
    }

    void showTripsByStatus(string status) const {
        if (status != "Scheduled" && status != "Completed") {
            cout << "Invalid trip status. Use Scheduled or Completed.\n";
            return;
        }
        bool found = false;
        int count = 0, passengerTotal = 0;
        for (const TripRecord &t : trips) {
            if (t.getStatus() == status) {
                t.display();
                found = true;
                count++;
                passengerTotal += t.getPassengerCount();
            }
        }
        if (!found) cout << "No trips found for the requested status.\n";
        else cout << "Status: " << status << " | Trips: " << count << " | Recorded passengers: " << passengerTotal << "\n";
    }
    void showVehicleUtilization() const {
        if (vehicles.empty()) { cout << "No vehicles available for utilization report.\n";
            return;
        }
        for (const Vehicle &v : vehicles) {
            int assigned = 0, completed = 0;
            for (const TripRecord &t : trips) if (t.getVehicleId() == v.getId()) { assigned++;
                if (t.getStatus() == "Completed") completed++;
            }
            cout << "Vehicle " << v.getId() << " | Trips assigned: " << assigned << " | Trips completed: " << completed << " | Current status: " << v.getAvailability() << "\n";
        }
    }

    void saveBinaryData() const {
        ofstream file("transport.bin", ios::binary);
        if (!file) {
            cout << "Unable to open binary file for writing.\n";
            return;
        }

        auto writeValue = [&](const auto &value) {
            file.write(reinterpret_cast<const char*>(&value), sizeof(value));
        };
        auto writeString = [&](const string &value) {
            size_t length = value.size();
            writeValue(length);
            if (length > 0) file.write(value.data(), static_cast<streamsize>(length));
        };

        const unsigned int version = 2;
        writeValue(version);
        writeValue(ticketCounter);

        size_t count = routes.size();
        writeValue(count);
        for (const Route &r : routes) {
            int id = r.getId();
            double fare = r.getFare();
            writeValue(id);
            writeString(r.getSource());
            writeString(r.getDestination());
            writeValue(fare);
        }

        count = schedules.size();
        writeValue(count);
        for (const Schedule &s : schedules) {
            int id=s.getScheduleId(), route=s.getRouteId(), seats=s.getTotalSeats(), booked=s.getBookedSeats();
            writeValue(id);
            writeValue(route);
            writeString(s.getBusNumber());
            writeString(s.getDepartureTime());
            writeValue(seats);
            writeValue(booked);
        }

        count = passengers.size();
        writeValue(count);
        for (const Passenger &p : passengers) {
            int ticket=p.getTicketId(), schedule=p.getScheduleId(), seat=p.getSeatNumber();
            writeValue(ticket);
            writeValue(schedule);
            writeString(p.getName());
            writeValue(seat);
        }

        count = stops.size();
        writeValue(count);
        for (const Stop &s : stops) {
            int route=s.getRouteId(), order=s.getStopOrder();
            double distance=s.getDistance();
            writeValue(route);
            writeString(s.getStopName());
            writeValue(order);
            writeValue(distance);
        }

        count = vehicles.size();
        writeValue(count);
        for (const Vehicle &v : vehicles) {
            int id=v.getId(), capacity=v.getCapacity();
            writeValue(id);
            writeString(v.getBusNumber());
            writeValue(capacity);
            writeString(v.getAvailability());
            writeString(v.getPermitStatus());
        }

        count = drivers.size();
        writeValue(count);
        for (const Driver &d : drivers) {
            int id=d.getId();
            writeValue(id);
            writeString(d.getName());
            writeString(d.getLicenseNumber());
            writeString(d.getPermitStatus());
            writeString(d.getAvailability());
        }

        count = trips.size();
        writeValue(count);
        for (const TripRecord &t : trips) {
            int id=t.getId(), schedule=t.getScheduleId(), vehicle=t.getVehicleId();
            int driver=t.getDriverId(), passengersCount=t.getPassengerCount();
            writeValue(id);
            writeValue(schedule);
            writeString(t.getDate());
            writeValue(vehicle);
            writeValue(driver);
            writeString(t.getStatus());
            writeValue(passengersCount);
        }

        count = payments.size();
        writeValue(count);
        for (const auto &entry : payments) { writeValue(entry.first);
            writeValue(entry.second);
        }

        if (file) cout << "All transport records saved successfully to transport.bin.\n";
        else cout << "Error writing binary data.\n";
    }

    void loadBinaryData() {
        ifstream file("transport.bin", ios::binary);
        if (!file) { cout << "Binary file not found.\n";
            return;
        }

        auto readValue = [&](auto &value) {
            file.read(reinterpret_cast<char*>(&value), sizeof(value));
            return static_cast<bool>(file);
        };
        auto readString = [&](string &value) {
            size_t length = 0;
            if (!readValue(length) || length > 1000000) return false;
            value.resize(length);
            if (length > 0) file.read(&value[0], static_cast<streamsize>(length));
            return static_cast<bool>(file);
        };
        auto readCount = [&](size_t &count) {
            return readValue(count) && count <= 100000;
        };

        unsigned int version = 0;
        int savedTicketCounter = 1;
        if (!readValue(version) || version != 2 || !readValue(savedTicketCounter) || savedTicketCounter < 1) {
            cout << "Invalid or unsupported binary file. Existing records were not changed.\n";
            return;
        }

        vector<Route> loadedRoutes;
        vector<Schedule> loadedSchedules;
        vector<Passenger> loadedPassengers;
        vector<Stop> loadedStops;
        vector<Vehicle> loadedVehicles;
        vector<Driver> loadedDrivers;
        vector<TripRecord> loadedTrips;
        map<int, double> loadedPayments;
        size_t count = 0;
        bool valid = true;

        valid = readCount(count);
        for (size_t i=0; valid && i<count; ++i) {
            int id=0;
            double fare=0;
            string source, destination;
            valid = readValue(id) && readString(source) && readString(destination) && readValue(fare);
            if (valid && id > 0 && fare > 0) loadedRoutes.push_back(Route(id,source,destination,fare));
            else if (valid) valid = false;
        }

        if (valid) valid = readCount(count);
        for (size_t i=0; valid && i<count; ++i) {
            int id=0, route=0, seats=0, booked=0;
            string bus,time;
            valid = readValue(id) && readValue(route) && readString(bus) && readString(time) && readValue(seats) && readValue(booked);
            if (valid && id>0 && route>0 && seats>0 && booked>=0 && booked<=seats)
            loadedSchedules.push_back(Schedule(id,route,bus,time,seats,booked));
            else if (valid) valid = false;
        }

        if (valid) valid = readCount(count);
        for (size_t i=0; valid && i<count; ++i) {
            int ticket=0, schedule=0, seat=0;
            string name;
            valid = readValue(ticket) && readValue(schedule) && readString(name) && readValue(seat);
            if (valid && ticket>0 && schedule>0 && seat>0)
            loadedPassengers.push_back(Passenger(ticket,schedule,name,seat));
            else if (valid) valid = false;
        }

        if (valid) valid = readCount(count);
        for (size_t i=0; valid && i<count; ++i) {
            int route=0, order=0;
            double distance=0;
            string name;
            valid = readValue(route) && readString(name) && readValue(order) && readValue(distance);
            if (valid && route>0 && order>0 && distance>=0) loadedStops.push_back(Stop(route,name,order,distance));
            else if (valid) valid = false;
        }

        if (valid) valid = readCount(count);
        for (size_t i=0; valid && i<count; ++i) {
            int id=0, capacity=0;
            string bus, availability, permit;
            valid = readValue(id) && readString(bus) && readValue(capacity) && readString(availability) && readString(permit);
            if (valid && id>0 && capacity>0) loadedVehicles.push_back(Vehicle(id,bus,capacity,availability,permit));
            else if (valid) valid = false;
        }

        if (valid) valid = readCount(count);
        for (size_t i=0; valid && i<count; ++i) {
            int id=0;
            string name, license, permit, availability;
            valid = readValue(id) && readString(name) && readString(license) && readString(permit) && readString(availability);
            if (valid && id>0) loadedDrivers.push_back(Driver(id,name,license,permit,availability));
            else if (valid) valid = false;
        }

        if (valid) valid = readCount(count);
        for (size_t i=0; valid && i<count; ++i) {
            int id=0, schedule=0, vehicle=0, driver=0, passengerCount=0;
            string date,status;
            valid = readValue(id) && readValue(schedule) && readString(date) && readValue(vehicle) &&
            readValue(driver) && readString(status) && readValue(passengerCount);
            if (valid && id>0 && schedule>0 && vehicle>0 && driver>0 && passengerCount>=0) {
                TripRecord trip(id,schedule,date,vehicle,driver);
                trip.restoreState(status,passengerCount);
                loadedTrips.push_back(trip);
            } else if (valid) valid = false;
        }

        if (valid) valid = readCount(count);
        for (size_t i=0; valid && i<count; ++i) {
            int ticket=0;
            double amount=0;
            valid = readValue(ticket) && readValue(amount);
            if (valid && ticket>0 && amount>=0) loadedPayments[ticket]=amount;
            else if (valid) valid = false;
        }

        if (valid) {
            set<int> ids;
            for (const Route &r : loadedRoutes) if (!ids.insert(r.getId()).second) valid = false;
            ids.clear();
            for (const Schedule &v : loadedSchedules) { if (!ids.insert(v.getScheduleId()).second) valid = false;
                bool exists = false;
                for (const Route &r : loadedRoutes) if (r.getId() == v.getRouteId()) exists = true;
                if (!exists) valid = false;
            }
            ids.clear();
            for (const Passenger &p : loadedPassengers) {
                 if (!ids.insert(p.getTicketId()).second) valid = false;
                bool exists = false;
                for (const Schedule &v : loadedSchedules)
                 if (v.getScheduleId() == p.getScheduleId()) exists = true;
                if (!exists) valid = false;
            }
            ids.clear();
            for (const Vehicle &v : loadedVehicles)
             if (!ids.insert(v.getId()).second) valid = false;
            ids.clear();
            for (const Driver &d : loadedDrivers)
             if (!ids.insert(d.getId()).second) valid = false;
            ids.clear();
            for (const TripRecord &t : loadedTrips) {
                if (!ids.insert(t.getId()).second) valid = false;
                bool sch=false, veh=false, drv=false;
                for (const Schedule &v : loadedSchedules) 
                 if (v.getScheduleId()==t.getScheduleId()) sch=true;
                for (const Vehicle &v : loadedVehicles)
                 if (v.getId()==t.getVehicleId()) veh=true;
                for (const Driver &d : loadedDrivers)
                  if (d.getId()==t.getDriverId()) drv=true;
                if (!sch || !veh || !drv || (t.getStatus()!="Scheduled" && t.getStatus()!="Completed")) valid=false;
            }
            for (const auto &entry : loadedPayments) {
                bool ticket=false;
                double fare=0;
                for (const Passenger &p : loadedPassengers) if (p.getTicketId()==entry.first) {
                    ticket=true;
                    for (const Schedule &sc : loadedSchedules) if (sc.getScheduleId()==p.getScheduleId())
                    for (const Route &r : loadedRoutes) if (r.getId()==sc.getRouteId()) fare=r.getFare();
                }
                if (!ticket || entry.second > fare) valid=false;
            }
        }
        if (!valid) {
            cout << "Binary file is incomplete or invalid. Existing records were not changed.\n";
            return;
        }

        routes.swap(loadedRoutes);
        schedules.swap(loadedSchedules);
        passengers.swap(loadedPassengers);
        stops.swap(loadedStops);
        vehicles.swap(loadedVehicles);
        drivers.swap(loadedDrivers);
        trips.swap(loadedTrips);
        payments.swap(loadedPayments);
        ticketCounter=savedTicketCounter;
        completedSchedules.clear();
        for (const TripRecord &t : trips) if (t.getStatus()=="Completed") completedSchedules.insert(t.getScheduleId());
        cout << "Binary data loaded successfully. All saved transport records were restored.\n";
    }

    void saveData() const {
        ofstream routeFile("routes.txt");
        ofstream scheduleFile("schedules.txt");
        ofstream passengerFile("passengers.txt");
        ofstream stopFile("stops.txt");
        ofstream vehicleFile("vehicles.txt");
        ofstream driverFile("drivers.txt");
        ofstream tripFile("trips.txt");
        ofstream paymentFile("payments.txt");
        if (!routeFile || !scheduleFile || !passengerFile || !stopFile || !vehicleFile || !driverFile || !tripFile || !paymentFile) {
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

        stopFile << stops.size() << "\n";
        for (const Stop &s : stops) stopFile << s.getRouteId() << " " << quoted(s.getStopName()) << " " << s.getStopOrder() << " " << s.getDistance() << "\n";
        vehicleFile << vehicles.size() << "\n";
        for (const Vehicle &v : vehicles) vehicleFile << v.getId() << " " << quoted(v.getBusNumber()) << " " << v.getCapacity() << " " << quoted(v.getAvailability()) << " " << quoted(v.getPermitStatus()) << "\n";
        driverFile << drivers.size() << "\n";
        for (const Driver &d : drivers) driverFile << d.getId() << " " << quoted(d.getName()) << " " << quoted(d.getLicenseNumber()) << " " << quoted(d.getAvailability()) << " " << quoted(d.getPermitStatus()) << "\n";
        tripFile << trips.size() << "\n";
        for (const TripRecord &t : trips) tripFile << t.getId() << " " << t.getScheduleId() << " " << quoted(t.getDate()) << " " << t.getVehicleId() << " " << t.getDriverId() << " " << quoted(t.getStatus()) << " " << t.getPassengerCount() << "\n";
        paymentFile << payments.size() << "\n";
        for (const auto &entry : payments) paymentFile << entry.first << " " << setprecision(17) << entry.second << "\n";

        if (!routeFile || !scheduleFile || !passengerFile || !stopFile || !vehicleFile || !driverFile || !tripFile || !paymentFile)
        cout << "Error occurred while writing data files.\n";
        else
        cout << "Data saved successfully to all transport data files.\n";
    }

    void loadData() {
        ifstream routeFile("routes.txt");
        if (!routeFile) cout << "routes.txt not found. Starting with no saved routes.\n";
        else {
            int count;
            if (!(routeFile >> count) || count < 0) cout << "Invalid routes.txt format. Routes not loaded.\n";
            else {
                for (int i = 0; i < count; i++) {
                    int id;
                    string src, dest;
                    double fare;
                    if (!(routeFile >> id >> quoted(src) >> quoted(dest) >> fare)) {
                        cout << "Error reading routes.txt. Remaining routes skipped.\n";
                        break;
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
                    int id, rId, seats, booked;
                    string bus, time;
                    if (!(scheduleFile >> id >> rId >> quoted(bus) >> quoted(time) >> seats >> booked)) {
                        cout << "Error reading schedules.txt. Remaining schedules skipped.\n";
                        break;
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
                    int tId, sId, seat;
                    string name;
                    if (!(passengerFile >> tId >> sId >> quoted(name) >> seat)) {
                        cout << "Error reading passengers.txt. Remaining passengers skipped.\n";
                        break;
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
        ifstream stopFile("stops.txt");
        if (stopFile) { int count;
            if (stopFile >> count && count >= 0 && count <= 100000) for (int i=0;i<count;i++) { int rId,order;
                double distance;
                string name;
                if (!(stopFile >> rId >> quoted(name) >> order >> distance)) break;
                if (routeExists(rId) && order > 0 && distance >= 0) stops.push_back(Stop(rId,name,order,distance));
            } }
        ifstream vehicleFile("vehicles.txt");
        if (vehicleFile) { int count;
            if (vehicleFile >> count && count >= 0 && count <= 100000) for (int i=0;i<count;i++) { int id,capacity;
                string bus,available,permit;
                if (!(vehicleFile >> id >> quoted(bus) >> capacity >> quoted(available) >> quoted(permit))) break;
                if (id > 0 && capacity > 0 && !vehicleExists(id)) vehicles.push_back(Vehicle(id,bus,capacity,available,permit));
            } }
        ifstream driverFile("drivers.txt");
        if (driverFile) { int count;
            if (driverFile >> count && count >= 0 && count <= 100000) for (int i=0;i<count;i++) { int id;
                string name,license,available,permit;
                if (!(driverFile >> id >> quoted(name) >> quoted(license) >> quoted(available) >> quoted(permit))) break;
                if (id > 0 && !driverExists(id)) drivers.push_back(Driver(id,name,license,permit,available));
            } }
        ifstream tripFile("trips.txt");
        if (tripFile) { int count;
            if (tripFile >> count && count >= 0 && count <= 100000) for (int i=0;i<count;i++) { int id,sId,vId,dId,passengerCount;
                string date,status;
                if (!(tripFile >> id >> sId >> quoted(date) >> vId >> dId >> quoted(status) >> passengerCount)) break;
                if (findSchedule(sId) && vehicleExists(vId) && driverExists(dId) && !tripExists(id)) { TripRecord trip(id,sId,date,vId,dId);
                    if (status == "Completed") trip.complete(passengerCount);
                    trips.push_back(trip);
                } } }
        ifstream paymentFile("payments.txt");
        if (paymentFile) { int count;
            if (paymentFile >> count && count >= 0 && count <= 100000) for (int i=0;i<count;i++) { int id;
                double amount;
                if (!(paymentFile >> id >> amount)) break;
                if (ticketExists(id) && amount >= 0 && amount <= getTicketFare(id)) payments[id] = amount;
            } }
        cout << "Saved data loading completed.\n";
    }
};

int main() {
    TransportSystem system;
    system.loadData();
    system.loadBinaryData();
    int choice;

    do {
        cout << "\n1. Add Route\n";
        cout << "2.  Show Routes / Route Stops\n";
        cout << "3.  Search Route\n";
        cout << "4.  Modify Route\n";
        cout << "5.  Add Schedule\n";
        cout << "6.  Show Schedules / Vehicles / Drivers / Trips\n";
        cout << "7.  Search Schedule\n";
        cout << "8.  Modify Schedule\n";
        cout << "9.  Passenger Booking\n";
        cout << "10. Cancel Booking\n";
        cout << "11. Reports\n";
        cout << "12. Search Ticket\n";
        cout << "13. Filter Passengers by Schedule\n";
        cout << "14. Schedule / Trip Management and Summary\n";
        cout << "15. Sort Routes\n";
        cout << "16. Save / Load Data\n";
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
                case 2: {
                    system.showRoutes();
                    cout << "1. Add route stop  2. Show route stops  0. Back\n";
                    int sub = readInt("Enter choice: ");
                    if (sub == 1) {
                        int r = readInt("Enter Route ID: ");
                        string n = readText("Enter Stop Name: ");
                        int o = readInt("Enter Stop Order: ");
                        double d = readNonNegativeDouble("Enter Distance: ");
                        system.addStop(r, n, o, d);
                    } else if (sub == 2) system.showStops(readInt("Enter Route ID: "));
                    else if (sub != 0) cout << "Invalid choice.\n";
                    break;
                }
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
                    int id = readInt("Enter Schedule ID: ");
                    int r = readInt("Enter Route ID: ");
                    string bus = readText("Enter Bus Number: ");
                    string time = readText("Enter Departure Time: ");
                    int seats = readInt("Enter Total Seats: ");
                    system.addSchedule(id, r, bus, time, seats);
                    break;
                }
                case 6: {
                    system.showSchedules();
                    cout << "1. Add vehicle    2. Show vehicles   3. Add driver      4. Show drivers\n";
                    cout << "5. Schedule trip  6. Show trips      7. Search vehicle  8. Update vehicle\n";
                    cout << "9. Search driver  10. Update driver  11. Search trip    0. Back\n";
                    int sub = readInt("Enter choice: ");
                    if (sub == 1) {
                        int id = readInt("Vehicle ID: ");
                        string bus = readText("Bus number: ");
                        int cap = readInt("Capacity: ");
                        string permit = readText("Permit (Valid/Expired/Pending): ");
                        system.addVehicle(id, bus, cap, permit);
                    } else if (sub == 2) system.showVehicles();
                    else if (sub == 3) {
                        int id = readInt("Driver ID: ");
                        string name = readText("Driver name: ");
                        string lic = readText("License number: ");
                        string permit = readText("Permit (Valid/Expired/Pending): ");
                        system.addDriver(id, name, lic, permit);
                    } else if (sub == 4) system.showDrivers();
                    else if (sub == 5) {
                        int id = readInt("Trip ID: ");
                        int sch = readInt("Schedule ID: ");
                        string date = readText("Date: ");
                        int v = readInt("Vehicle ID: ");
                        int d = readInt("Driver ID: ");
                        system.scheduleTrip(id, sch, date, v, d);
                    } else if (sub == 6) system.showTrips();
                    else if (sub == 7) system.searchVehicle(readInt("Vehicle ID: "));
                    else if (sub == 8) {
                        int id=readInt("Vehicle ID: ");
                        string bus=readText("Bus number: ");
                        int cap=readInt("Capacity: ");
                        string permit=readText("Permit (Valid/Expired/Pending): ");
                        string status=readText("Availability (Available/Assigned/Unavailable): ");
                        system.updateVehicle(id,bus,cap,permit,status);
                    } else if (sub == 9) system.searchDriver(readInt("Driver ID: "));
                    else if (sub == 10) {
                        int id=readInt("Driver ID: ");
                        string name=readText("Name: ");
                        string license=readText("License: ");
                        string permit=readText("Permit (Valid/Expired/Pending): ");
                        string status=readText("Availability (Available/Assigned/Unavailable): ");
                        system.updateDriver(id,name,license,permit,status);
                    } else if (sub == 11) system.searchTrip(readInt("Trip ID: "));
                    else if (sub != 0) cout << "Invalid choice.\n";
                    break;
                }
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
                    int id = readInt("Enter Schedule ID: ");
                    string name = readText("Enter Passenger Name: ");
                    system.bookTicket(id, name);
                    break;
                }
                case 10:
                system.cancelTicket(readInt("Enter Ticket ID to cancel: "));
                break;
                case 11: {
                    system.showPassengers();
                    cout << "1. Payment report  2. Occupancy report  3. Pending trips\n";
                    cout << "4. Trips by date   5. Vehicle use       6. Trip status   7. Overdue trips  0. Back\n";
                    int sub = readInt("Enter choice: ");
                    if (sub == 1) system.showPaymentReport();
                    else if (sub == 2) system.showOccupancyReport();
                    else if (sub == 3) system.showPendingTrips();
                    else if (sub == 4) system.showTripsByDate(readText("Enter date: "));
                    else if (sub == 5) system.showVehicleUtilization();
                    else if (sub == 6) system.showTripsByStatus(readText("Status (Scheduled/Completed): "));
                    else if (sub == 7) system.showOverdueTrips(readText("Today's date (YYYY-MM-DD): "));
                    else if (sub != 0) cout << "Invalid choice.\n";
                    break;
                }
                case 12:
                system.searchTicket(readInt("Enter Ticket ID to search: "));
                break;
                case 13:
                system.showPassengersBySchedule(readInt("Enter Schedule ID: "));
                break;
                case 14: {
                    system.showSummary();
                    cout << "1. Complete trip  2. Record ticket payment  0. Back\n";
                    int sub = readInt("Enter choice: ");
                    if (sub == 1) system.completeTrip(readInt("Enter Trip ID: "));
                    else if (sub == 2) {
                        int id = readInt("Ticket ID: ");
                        double amount = readDouble("Payment amount: ");
                        system.recordPayment(id, amount);
                    } else if (sub != 0) cout << "Invalid choice.\n";
                    break;
                }
                case 15: {
                    cout << "1. Route ID  2. Source  3. Destination  4. Fare\n";
                    system.sortRoutesByField(readInt("Select sorting field: "));
                    break;
                }
                case 16: {
                    cout << "1. Save text data  2. Save binary data  3. Load binary data\n";
                    int sub = readInt("Enter choice: ");
                    if (sub == 1) system.saveData();
                    else if (sub == 2) system.saveBinaryData();
                    else if (sub == 3) system.loadBinaryData();
                    else cout << "Invalid choice.\n";
                    break;
                }
                case 17:
                system.saveData();
                system.saveBinaryData();
                cout << "Exiting program.\n";
                break;
                default:
                cout << "Invalid menu choice! Please select 1 to 17.\n";
            }
        } catch (const exception &e) {
            cout << "Operation error: " << e.what() << "\n";
        }
    } while (choice != 17);
    return 0;
}
