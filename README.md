# Vehicle Inspection System

C++20 console application for managing vehicle inspection appointments.

## Features

- Create appointments and search by ID or registration number.
- Sort appointments by date using insertion sort.
- Accept vehicles and record inspection results.
- Determine approval or rejection.
- Display inspection documents.
- Cancel appointments before vehicle acceptance.
- Save and load data from a text file.

## Workflow

Booked → Accepted → Processing → Completed → Document issued

Invalid transitions and completion with unchecked items are blocked.

## Implementation

- Classes: `Car`, `InspectionItem`, `InspectionAppointment`, `InspectionSystem`.
- Data structures: `std::vector`.
- Algorithms: linear search, insertion sort.
- Persistence: C++ file streams.
