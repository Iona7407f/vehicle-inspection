#include "../include/InspectionAppointment.h"
#include "../include/InspectionItem.h"
#include "../include/Car.h"
#include <iostream>
#include <ostream>

InspectionAppointment::InspectionAppointment(uint32_t ID_registration, Car vehicle, std::string date_time)
    :ID_registration(ID_registration),vehicle(vehicle),date_time(date_time), appointment_stage(AppointmentStatus::booked)
{
    inspection_items.emplace_back("Brakes");
    inspection_items.emplace_back("Lighting");
    inspection_items.emplace_back("Engine");
    inspection_items.emplace_back("Fuel system");
    inspection_items.emplace_back("Safety equipment");
}

bool InspectionAppointment::AcceptVehicle()
{
    if (appointment_stage == AppointmentStatus::booked)
    {
        appointment_stage = AppointmentStatus::accepted;
        return true;
    } else
    {
        return false;
    }
}

bool InspectionAppointment::CancelAppointment()
{
    if (appointment_stage == AppointmentStatus::booked)
    {
        appointment_stage = AppointmentStatus::cancelled;
        return true;
    }else
    {
        return false;
    }
}

bool InspectionAppointment::StartInspection()
{
    if (appointment_stage == AppointmentStatus::accepted)
    {
        appointment_stage = AppointmentStatus::processing;
        return true;
    }else
    {
        return false;
    }
}

bool InspectionAppointment::RecordItemResult(std::size_t index, bool passed)
{
    if (appointment_stage != AppointmentStatus::processing)
    {
        return false;
    }else if (index >= inspection_items.size())
    {
        return false;
    }else
    {
        inspection_items[index].RecordResult(passed);
        return true;
    }
}

bool InspectionAppointment::CompleteInspection()
{
    if (appointment_stage != AppointmentStatus::processing)
    {
        return false;
    }
    bool has_failures = false;
    for (std::size_t i = 0; i < inspection_items.size(); i++)
    {
        if (inspection_items[i].GetStatus() == TechInspectionStatus::unchecked)
        {
            return false;
        }
        if (inspection_items[i].GetStatus() == TechInspectionStatus::failed)
        {
            has_failures = true;
        }
    }
    if (has_failures == true)
    {
        inspection_decision = InspectionDecision::rejected;
    }else
    {
        inspection_decision = InspectionDecision::approved;
    }
    appointment_stage = AppointmentStatus::completed;
    return true;
}

bool InspectionAppointment::IssueDocument()
{
    if (appointment_stage != AppointmentStatus::completed || inspection_decision == InspectionDecision::pending)
    {
        return false;
    }else
    {
        appointment_stage = AppointmentStatus::document_issued;
        return true;
    }
}

void InspectionAppointment::PrintDocument() const
{
    if (appointment_stage == AppointmentStatus::completed || appointment_stage == AppointmentStatus::document_issued)
    {
        std::cout << "--------Inspection Document--------" << std::endl;
        std::cout << "Mark: " << vehicle.GetMark() << std::endl;
        std::cout << "Model: " << vehicle.GetModel() << std::endl;
        std::cout << "Registration number: " << vehicle.GetGovNumber() << std::endl;
        std::cout << "ID: " << ID_registration << std::endl;
        std::cout << "Date: " << date_time << std::endl;
        if (inspection_decision == InspectionDecision::approved) {
            std::cout << "Result: PASSED" << std::endl;
        }else if (inspection_decision == InspectionDecision::rejected) {
            std::cout << "Result: FAILED" << std::endl;
            for (std::size_t i = 0; i < inspection_items.size(); i++) {
                if (inspection_items[i].GetStatus() == TechInspectionStatus::failed) {
                    std::cout <<inspection_items[i].GetItemName() << std::endl;
                }
            }
        }
    }else
    {
        std::cout << "Document is not available" << std::endl;
    }
}

std::uint32_t InspectionAppointment::GetID() const
{
    return ID_registration;
}

void InspectionAppointment::PrintSummary() const
{
    std::cout << "\n----Appointments information----" << std::endl;
    std::cout << "ID appointment:  " << ID_registration << std::endl;
    std::cout << "Registration number:  " << vehicle.GetGovNumber() << std::endl;
    std::cout << "Appointment time:  " << date_time << std::endl;
}

std::string InspectionAppointment::GetGovNumber() const
{
    return vehicle.GetGovNumber();
}

std::string InspectionAppointment::GetDateTime() const
{
    return date_time;
}

void InspectionAppointment::PrintInspectionItems() const
{
    for (std::size_t i = 0; i < inspection_items.size(); i++)
    {
        std::cout << i << ". ";
        std::cout << inspection_items[i].GetItemName() << " - ";
        if (inspection_items[i].GetStatus() == TechInspectionStatus::unchecked)
        {
            std::cout << "Unchecked" << std::endl;
        }else if (inspection_items[i].GetStatus() == TechInspectionStatus::passed)
        {
            std::cout << "Passed" << std::endl;
        }else
        {
            std::cout << "Failed" << std::endl;
        }
    }
}

AppointmentStatus InspectionAppointment::GetStage() const
{
    return appointment_stage;
}

void InspectionAppointment::Save(std::ostream& output) const
{
    output << ID_registration << '\n';
    output << vehicle.GetMark() << '\n';
    output << vehicle.GetModel() << '\n';
    output << vehicle.GetGovNumber() << '\n';
    output << date_time << '\n';

    output << static_cast<int>(appointment_stage) << '\n';
    output << static_cast<int>(inspection_decision) << '\n';
    output << inspection_items.size() << '\n';
    for (std::size_t i = 0; i < inspection_items.size(); i++)
    {
        output << inspection_items[i].GetItemName() << '\n';
        output << static_cast<int> (inspection_items[i].GetStatus()) << '\n';
    }
}

bool InspectionAppointment::Load(std::istream& input, InspectionAppointment& appointment)
{
    std::uint32_t ID_registration;
    std::string mark;
    std::string model;
    std::string gov_number;
    std::string date_time;
    input >> ID_registration;
    if (!input)
    {
        return false;
    }
    input.ignore();
    std::getline(input, mark);
    std::getline(input, model);
    std::getline(input, gov_number);
    std::getline(input, date_time);
    if (!input)
    {
        return false;
    }
    std::uint32_t stage_value;
    std::uint32_t decision_value;
    std::size_t item_count;
    input >> stage_value;
    input >> decision_value;
    input >> item_count;
    if (!input)
    {
        return false;
    }
    if (stage_value > 5 || decision_value > 2)
    {
        return false;
    }else if (item_count != 5)
    {
        return false;
    }
    input.ignore();
    std::vector<InspectionItem> loaded_items;
    for (std::size_t i = 0; i < item_count; i++)
    {
        std::string item_name;
        std::getline(input, item_name);
        int status_value;
        input >> status_value;
        if (!input)
        {
            return false;
        }else if (status_value < 0 || status_value > 2)
        {
            return false;
        }
        input.ignore();
        InspectionItem item(item_name);
        if (status_value == 1)
        {
            item.RecordResult(true);
        }else if (status_value == 2)
        {
            item.RecordResult(false);
        }
        loaded_items.push_back(item);
    }
    Car car(mark, model, gov_number);
    InspectionAppointment loaded_appointment(ID_registration, car, date_time);
    loaded_appointment.appointment_stage = static_cast <AppointmentStatus> (stage_value);
    loaded_appointment.inspection_decision = static_cast <InspectionDecision> (decision_value);
    loaded_appointment.inspection_items = loaded_items;
    appointment = loaded_appointment;
    return true;
}