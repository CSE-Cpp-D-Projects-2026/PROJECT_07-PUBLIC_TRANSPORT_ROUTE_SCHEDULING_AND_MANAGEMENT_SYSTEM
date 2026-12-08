# Public Transport Route, Scheduling and Passenger Management System

A beginner-friendly, menu-driven C++ console application for managing
public transport routes, schedules, passenger bookings, ticket
cancellation, and basic reports.

This project is implemented in **one C++ source file** and keeps the
original four classes:

-   `Route`
-   `Schedule`
-   `Passenger`
-   `TransportSystem`

## Features

-   Add, display, search, and modify routes.
-   Prevent duplicate Route IDs.
-   Validate required route details and positive fares.
-   Add, display, search, and modify schedules.
-   Check that a schedule refers to an existing Route ID.
-   Prevent duplicate Schedule IDs.
-   Validate seat capacity and prevent reducing capacity below the
    number of booked seats.
-   Book passengers and assign ticket IDs and available seat numbers.
-   Prevent bookings when a schedule is full.
-   Cancel tickets and restore seat availability.
-   Search for a ticket by Ticket ID.
-   Display all passengers or filter passengers by Schedule ID.
-   Display a schedule-wise passenger count, available-seat count, and
    estimated booking revenue.
-   Sort routes by Route ID.
-   Save data to text files and load saved data when the program starts.
-   Handle missing data files and invalid menu choices.

## Requirements

-   A C++ compiler that supports **C++17** (for example, GCC or MinGW).
-   A terminal or command prompt.

## Files

The application source code is:

``` text
transport_modified.cpp
```

When the program runs, it reads and writes these data files in its
**current working directory**:

  -----------------------------------------------------------------------
  File                                Stored information
  ----------------------------------- -----------------------------------
  `routes.txt`                        Route IDs, source, destination, and
                                      fare

  `schedules.txt`                     Schedule IDs, related Route IDs,
                                      bus number, departure time, total
                                      seats, and booked-seat count

  `passengers.txt`                    Ticket counter, ticket IDs,
                                      Schedule IDs, passenger names, and
                                      seat numbers
  -----------------------------------------------------------------------

The three `.txt` files are data files created by the application. They
are not additional C++ source files.

**Important:** Keep the three text files in the program's working
directory if you want the application to restore previously saved
records. If a file is missing, the program reports that it was not found
and continues without that saved data.

## Compile and run

### GCC / MinGW

Open a terminal in the folder containing `transport_modified.cpp` and
compile:

``` bash
g++ -std=c++17 -Wall -Wextra -pedantic transport_modified.cpp -o transport
```

Run on Windows:

``` bash
transport.exe
```

Run on Linux or macOS:

``` bash
./transport
```

The program calls `loadData()` when it starts. It saves data when you
select **16. Save Data** and again when you select **17. Exit**.

## Menu options

  ------------------------------------------------------------------------
                        Option Operation             Description
  ---------------------------- --------------------- ---------------------
                             1 Add Route             Enter a new Route ID,
                                                     source, destination,
                                                     and positive fare.

                             2 Show Routes           Display all stored
                                                     routes in their
                                                     current vector order.

                             3 Search Route          Find and display a
                                                     route using its Route
                                                     ID.

                             4 Modify Route          Update the source,
                                                     destination, and fare
                                                     of an existing route.

                             5 Add Schedule          Create a schedule
                                                     linked to an existing
                                                     Route ID.

                             6 Show Schedules        Display all schedules
                                                     and their seat
                                                     availability.

                             7 Search Schedule       Find a schedule using
                                                     its Schedule ID.

                             8 Modify Schedule       Update bus number,
                                                     departure time, and
                                                     total seats, subject
                                                     to capacity
                                                     validation.

                             9 Passenger Booking     Book a passenger on
                                                     an existing schedule
                                                     and display the
                                                     ticket ID, seat
                                                     number, and route
                                                     fare.

                            10 Cancel Booking        Cancel a ticket and
                                                     restore one seat on
                                                     the related schedule.

                            11 Passenger Report      Display all passenger
                                                     bookings, or an
                                                     empty-report message
                                                     if there are none.

                            12 Search Ticket         Find a passenger
                                                     booking using its
                                                     Ticket ID.

                            13 Filter Passengers by  Display only
                               Schedule              passengers whose
                                                     Schedule ID matches
                                                     the entered ID.

                            14 Schedule Summary and  For each schedule,
                               Revenue Report        show passenger count,
                                                     available seats, and
                                                     estimated revenue.

                            15 Sort Routes by ID     Sort the route vector
                                                     in ascending Route ID
                                                     order and display the
                                                     sorted routes.

                            16 Save Data             Write routes,
                                                     schedules, and
                                                     passengers to their
                                                     text files.

                            17 Exit                  Save the data and
                                                     close the
                                                     application.
  ------------------------------------------------------------------------

## Example workflow

Use this sequence to try the main features:

1.  Select **1** and add a route, for example Route ID `101`, source
    `Chennai`, destination `Coimbatore`, and fare `50`.
2.  Select **5** and add a schedule, for example Schedule ID `501`,
    Route ID `101`, bus number `BUS-01`, departure time `09:00 AM`, and
    2 seats.
3.  Select **9** and book a passenger for Schedule ID `501`.
4.  Select **9** again to book a second passenger on Schedule ID `501`.
5.  Try a third booking. It should be rejected because the schedule has
    only 2 seats.
6.  Select **13**, enter Schedule ID `501`, and view only passengers on
    that schedule.
7.  Select **14** to view schedule passenger count, available seats, and
    estimated revenue.
8.  Select **15** to sort routes by Route ID.
9.  Select **16** to save the records.
10. Select **17** to exit. Run the application again to check that saved
    records load automatically.

## Validation and behavior

-   Route IDs and Schedule IDs must be positive and unique within their
    respective record types.
-   A schedule must refer to an existing Route ID.
-   Route source, destination, bus number, departure time, and passenger
    name cannot be blank.
-   Fare and total seat count must be greater than zero.
-   A schedule cannot be booked beyond its available capacity.
-   A schedule's total seats cannot be changed to a value lower than its
    current booked-seat count.
-   A missing Route ID, Schedule ID, or Ticket ID produces a not-found
    or rejection message.
-   Invalid non-numeric menu input is handled by the integer input
    helper; unsupported numeric menu choices display an error and return
    to the menu.

## Test-case coverage notes

The following is an **implementation-level assessment** against the 28
scenarios in the Project 07 specification. It is not a guarantee that an
external evaluator will accept every test with every possible input.

  -----------------------------------------------------------------------------
  Test case         Scenario                Assessment        Notes
  ----------------- ----------------------- ----------------- -----------------
  TC01              Create a primary record Pass              Routes can be
                                                              created.

  TC02              Duplicate identifier    Pass              Duplicate Route
                                                              and Schedule IDs
                                                              are rejected.

  TC03              Search existing record  Pass              Routes and
                                                              schedules can be
                                                              searched by ID.

  TC04              Search missing record   Pass              Not-found
                                                              messages are
                                                              displayed.

  TC05              Modify record           Pass              Existing routes
                                                              and schedules can
                                                              be modified.

  TC06              Invalid mandatory field Pass              Blank text fields
                                                              are rejected.

  TC07              Register related entity Pass              Schedules are
                                                              linked to
                                                              existing routes.

  TC08              Unknown reference       Pass              A schedule with
                                                              an unknown Route
                                                              ID is rejected.

  TC09              Valid transaction       Pass              Passenger booking
                                                              is supported.

  TC10              Invalid quantity/value  Pass              Positive fare,
                                                              IDs, and seat
                                                              quantities are
                                                              checked.

  TC11              Availability/capacity   Pass              Booking is
                    check                                     rejected when no
                                                              seats remain.

  TC12              Status update           Not implemented   Route/schedule
                                                              status fields are
                                                              not included.

  TC13              Invalid status          Not implemented   Status
                    transition                                transitions are
                                                              not included.

  TC14              Cancel transaction      Pass              Ticket
                                                              cancellation
                                                              restores schedule
                                                              capacity.

  TC15              Process multiple        Pass              Multiple bookings
                    requests                                  can be processed
                                                              sequentially.

  TC16              Calculate charge/total  Pass              Route fare is
                                                              shown at booking
                                                              and used in the
                                                              revenue summary.

  TC17              Partial payment/update  Not implemented   Payment records
                                                              and outstanding
                                                              balances are not
                                                              included.

  TC18              Generate summary report Partial           A schedule-wise
                                                              summary is
                                                              provided, but not
                                                              a date-wise
                                                              report.

  TC19              Generate exception      Not implemented   Pending/overdue
                    report                                    exception reports
                                                              are not included.

  TC20              Sort records            Pass              Routes can be
                                                              sorted by Route
                                                              ID.

  TC21              Search/filter records   Pass              Passenger records
                                                              can be filtered
                                                              by Schedule ID.

  TC22              Boundary condition      Partial           Seat capacity
                                                              limits are
                                                              checked, but no
                                                              project-defined
                                                              maximum is
                                                              specified.

  TC23              No data available       Pass              Empty passenger
                                                              and schedule
                                                              reports display
                                                              messages.

  TC24              Save records            Pass              Data is saved to
                                                              text files.

  TC25              Reload records          Pass              Saved text
                                                              records are
                                                              loaded at
                                                              startup.

  TC26              Missing file            Pass              Missing files are
                                                              reported and
                                                              handled without
                                                              intentionally
                                                              terminating the
                                                              program.

  TC27              Binary persistence      Not implemented   Persistence uses
                                                              text files, not
                                                              binary files.

  TC28              Invalid menu option     Pass              Unsupported
                                                              numeric menu
                                                              choices display
                                                              an error and the
                                                              menu continues.
  -----------------------------------------------------------------------------

**Summary:** 21 assessed as Pass, 2 as Partial, and 5 as Not
Implemented. These figures describe feature coverage, not independently
verified results for all 28 test cases.

## Current limitations

This version focuses on the features that fit the original four-class
design. It does not currently implement:

-   Separate vehicle and driver records.
-   Trip completion and trip passenger-count recording.
-   Route or schedule status management and status transitions.
-   Partial payments and outstanding balances.
-   Date-wise summary or pending/overdue exception reports.
-   Binary file persistence.
-   All advanced C++ concepts listed in the project specification, such
    as inheritance, polymorphism, templates, function pointers, operator
    overloading, and multiple STL containers.

## Notes

-   The fare displayed for a booking is taken from the route associated
    with its schedule.
-   Revenue in the summary is calculated as the number of current
    passenger bookings multiplied by the route fare. It represents
    estimated booking revenue, not confirmed payment collection.
-   Sorting changes the order of routes in the in-memory vector. Saving
    after sorting writes that current order to `routes.txt`.
-   Back up the `.txt` data files before manually editing or deleting
    them.

## Project structure

``` text
Project Folder/
|
|-- transport_modified.cpp
|-- routes.txt          (created by the program)
|-- schedules.txt       (created by the program)
|-- passengers.txt      (created by the program)
|-- README.md
```
