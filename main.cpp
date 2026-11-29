#include <iostream>
#include "InspectionSystem.h"
#include "Car.h"

int main()
{
    InspectionSystem inspectionSystem;
    int choice = -1;
    std::cout << "----MENU----" << std::endl;
    while (choice != 0)
    {
        std::cout << "\n1. Create appointment" << std::endl;
        std::cout << "2. Show appointments" << std::endl;
        std::cout << "3. Find by registration number" << std::endl;
        std::cout << "4. Sort by date" << std::endl;
        std::cout << "0. Exit" << std::endl;
        std::cout << "Choose number" << std::endl;
        std::cin >> choice;
        switch (choice)
        {
            case 1:
                {
                    std::string mark;
                    std::string model;
                    std::string gov_number;
                    std::string datetime;
                    std::cout << "Enter car mark : ";
                    std::getline(std::cin >> std::ws, mark);
                    std::cout << "Enter car model : ";
                    std::getline(std::cin >> std::ws, model);
                    std::cout << "Enter car registration number : ";
                    std::getline(std::cin >> std::ws, gov_number);
                    std::cout << "Enter appointment date and time (YYYY-MM-DD HH:MM): ";
                    std::getline(std::cin >> std::ws, datetime);
                    Car car(mark, model, gov_number);
                    std::uint32_t appointment_id = inspectionSystem.CreateAppointment(car, datetime);
                    std::cout << appointment_id << std::endl;
                    break;
                }
            case 2: inspectionSystem.PrintAppointments(); break;
            case 3:
                {
                    std::string number_plate;
                    std::cout << "Enter registration number : ";
                    std::getline(std::cin >> std::ws, number_plate);
                    std::vector<std::uint32_t> founds_ids = inspectionSystem.FindAppointmentByGovNumber(number_plate);
                    if (founds_ids.empty())
                    {
                        std::cout << "No appointment found" << std::endl;
                    }else
                    {
                        for (std::size_t i = 0; i < founds_ids.size(); ++i)
                        {
                            InspectionAppointment* appointment = inspectionSystem.FindAppointment(founds_ids[i]);
                            if (appointment != nullptr)
                            {
                                appointment->PrintSummary();
                            }
                        }
                    }
                    break;
                }
            case 4: inspectionSystem.SortByDate(); inspectionSystem.PrintAppointments(); break;
            case 0: std::cout << "Goodbye"; break;
            default: std::cout << "Invalid choice\n"; break;
        }
    }
}