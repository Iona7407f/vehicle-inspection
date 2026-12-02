#include <iostream>
#include "../include/InspectionSystem.h"
#include "../include/Car.h"
#include <limits>

int main()
{
    InspectionSystem inspectionSystem;
    if (inspectionSystem.LoadFromFile("appointments.txt") == true)
    {
        std::cout << "Data loaded" << std::endl;
    }else
    {
        std::cout << "Couldn't load data. Starting with an empty list" << std::endl;
    }
    int choice = -1;
    std::cout << "----MENU----" << std::endl;
    while (choice != 0)
    {
        std::cout << "\n1. Create appointment" << std::endl;
        std::cout << "2. Show appointments" << std::endl;
        std::cout << "3. Find by registration number" << std::endl;
        std::cout << "4. Sort by date" << std::endl;
        std::cout << "5. Accept vehicle" << std::endl;
        std::cout << "6. Save data" << std::endl;
        std::cout << "0. Exit" << std::endl;
        std::cout << "Choose number" << std::endl;
        std::cin >> choice;
        if (!std::cin)
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout  << "Invalid input. Enter a menu number."<< std::endl;
            continue;
        }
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
                    if (!inspectionSystem.CheckDateTime(datetime))
                    {
                        std::cout << "Invalid date or time. Use format YYYY-MM-DD HH:MM." << std::endl;
                        break;
                    }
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
            case 5:
            {
                std::uint32_t id_appointment;
                std::cout << "Enter appointment id : ";
                std::cin >> id_appointment;
                if (!std::cin)
                {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout  << "Invalid input. Enter a numeric appointment ID."<< std::endl;
                    break;
                }
                InspectionAppointment* appointment = inspectionSystem.FindAppointment(id_appointment);
                if (appointment == nullptr)
                {
                    std::cout << "Appointment not found" << std::endl;
                }else
                {
                    int option = -1;
                    while (option != 0)
                    {
                        std::cout << "1. Accept vehicle" << std::endl;
                        std::cout << "2. Start/continue inspection" << std::endl;
                        std::cout << "3. Complete inspection" << std::endl;
                        std::cout << "4. Issue Document" << std::endl;
                        std::cout << "5. Cancel appointment" << std::endl;
                        std::cout << "0. Back" << std::endl;
                        std::cout << "Choose number" << std::endl;
                        std::cin >> option;
                        if (!std::cin)
                        {
                            std::cin.clear();
                            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                            std::cout  << "Invalid input. Enter a menu number."<< std::endl;
                            continue;
                        }
                        switch (option)
                        {
                        case 1:
                            {
                                if (appointment->AcceptVehicle() == true)
                                {
                                    std::cout << "Vehicle accepted" << std ::endl;
                                }else
                                {
                                    std::cout << "Cannot accept vehicle at the current stage" << std::endl;
                                }
                                break;
                            }
                        case 2:
                            {
                                if (appointment->GetStage() == AppointmentStatus::accepted)
                                {
                                    appointment->StartInspection();
                                }
                                if (appointment->GetStage() == AppointmentStatus::processing)
                                {
                                    int item_index = 0;
                                    while (item_index != -1)
                                    {
                                        appointment->PrintInspectionItems();
                                        int result;
                                        std::cout << "Enter item index (-1 = Back): ";
                                        std::cin >> item_index;
                                        if (!std::cin)
                                        {
                                            std::cin.clear();
                                            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                                            std::cout  << "Invalid input. Enter an item index."<< std::endl;
                                            continue;
                                        }
                                        if (item_index == -1){ break; }
                                        else if (item_index < 0) {std::cout << "Invalid item index" << std::endl; continue; }
                                        std::cout << "Enter inspection result (1 = Passed, 0 = Failed): "<< std::endl;
                                        std::cin >> result;
                                        if (!std::cin)
                                        {
                                            std::cin.clear();
                                            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                                            std::cout  << "Invalid input. Enter 0 or 1."<< std::endl;
                                            continue;
                                        }
                                        if (result != 1 && result != 0)
                                        {
                                            std::cout << "Invalid result. Enter 0 or 1." << std::endl;
                                        }else
                                        {
                                            if (appointment->RecordItemResult(item_index, result == 1))
                                            {
                                                std::cout << "Result recorded"<< std::endl;
                                            }else
                                            {
                                                std::cout << "Invalid item index" << std::endl;
                                            }
                                        }
                                    }
                                }else
                                {
                                    std::cout<< "Inspection isn't available at the current stage"<< std::endl;
                                }
                                break;
                            }
                        case 3:
                            {
                                if (appointment->CompleteInspection() == true)
                                {
                                    std::cout << "Inspection completed" << std::endl;
                                }else
                                {
                                    std::cout << "You need to finish all stages" << std::endl;
                                }
                                break;
                            }
                        case 4:
                            {
                                if (appointment->GetStage() == AppointmentStatus::document_issued)
                                {
                                    appointment->PrintDocument();
                                }
                                else if (appointment->IssueDocument() == true)
                                {
                                    appointment->PrintDocument();
                                }else
                                {
                                    std::cout << "Cannot issue document. Complete the inspection first."<<std::endl;
                                }
                                break;
                            }
                        case 5:
                            {
                                if (appointment->CancelAppointment() == true)
                                {
                                    std::cout << "Appointment cancelled" << std::endl;
                                }else
                                {
                                    std::cout << "Cannot cancel appointment. Cancellation is only available before vehicle acceptance." << std::endl;
                                }
                                break;
                            }
                        case 0: break;
                        default: std::cout << "Invalid choice\n"; break;
                        }
                    }
                }
                break;
            }
            case 6:
            {
                if (inspectionSystem.SaveToFile("appointments.txt") == true)
                {
                    std::cout << "Data succesfully saved" << std::endl;
                }else
                {
                    std::cout << "Failed to save data" << std::endl;
                }
                break;
            }
            case 0: std::cout << "Goodbye"; break;
            default: std::cout << "Invalid choice\n"; break;
        }
    }
}