#include "../include/InspectionSystem.h"
#include "../include/InspectionAppointment.h"
#include <fstream>
#include <string>

std::uint32_t InspectionSystem::CreateAppointment(const Car &car, std::string date_time)
{
    std::uint32_t current_id = next_id;
    appointments.emplace_back(current_id, car, date_time);
    next_id++;
    return current_id;
}

InspectionAppointment* InspectionSystem::FindAppointment(std::uint32_t id)
{
    for (std::size_t i = 0; i < appointments.size(); ++i)
    {
        if (appointments[i].GetID() ==  id)
        {
            return &appointments[i];
        }
    }
    return nullptr;
}

void InspectionSystem::PrintAppointments() const
{
    if (appointments.empty())
    {
        std::cout << "Appointment is empty" << std::endl;
    }else
    {
        for (std::size_t i = 0; i < appointments.size(); ++i)
        {
            appointments[i].PrintSummary();
        }
    }
}

std::vector<std::uint32_t> InspectionSystem::FindAppointmentByGovNumber(const std::string& number_plate) const
{
    std::vector<std::uint32_t> numbers;
    for (std::size_t i = 0; i < appointments.size(); ++i)
    {
        if (appointments[i].GetGovNumber() == number_plate)
        {
            numbers.push_back(appointments[i].GetID());
        }
    }
    return numbers;
}

void InspectionSystem::SortByDate()
{
    for (std::size_t i = 1; i < appointments.size(); ++i)
    {
        InspectionAppointment key = appointments[i];
        std::size_t j = i;
        while (j > 0 && appointments[j - 1].GetDateTime() > key.GetDateTime())
        {
            appointments[j] = appointments[j - 1];
            --j;
        }
        appointments[j] = key;
    }
}

bool InspectionSystem::SaveToFile(const std::string& path) const
{
    std::ofstream output(path);
    if (!output)
    {
        return false;
    }
    output << appointments.size() << '\n';
    for (std::size_t i = 0; i < appointments.size(); ++i)
    {
        appointments[i].Save(output);
    }
    output.close();
    return !output.fail();
}

bool InspectionSystem::LoadFromFile(const std::string& path)
{
    std::ifstream input(path);
    if (!input)
    {
        return false;
    }
    std::size_t appointments_count;
    input >> appointments_count;
    if (!input)
    {
        return false;
    }
    std::vector<InspectionAppointment> loaded_appointments;
    std::uint32_t max_id = 0;
    for (std::size_t i = 0; i < appointments_count; ++i)
    {
        Car car("", "", "");
        std::uint32_t id = 0;
        InspectionAppointment loaded_appointment(id, car, "");
        if (InspectionAppointment::Load(input, loaded_appointment) == false)
        {
            return false;
        }
        loaded_appointments.push_back(loaded_appointment);
        if (loaded_appointment.GetID() > max_id)
        {
            max_id = loaded_appointment.GetID();
        }
    }
    appointments = loaded_appointments;
    next_id = max_id + 1;
    return true;
}

bool InspectionSystem::CheckDateTime(const std::string& value)
{
    if (value.size() != 16)
    {
        return false;
    }else if (value[4] != '-' || value[7] != '-' || value[10] != ' ' || value[13] != ':')
    {
        return false;
    }
    for (std::size_t i = 0; i < value.size(); ++i)
    {
        if (i == 4 || i == 7 || i == 10 || i == 13)
        {
            continue;
        }
        if (value[i] < '0' || value[i] > '9')
        {
            return false;
        }
    }
    std::uint16_t month = std::stoi(value.substr(5, 2));
    std::uint16_t day = std::stoi(value.substr(8, 2));
    std::uint16_t hour = std::stoi(value.substr(11, 2));
    std::uint16_t minute = std::stoi(value.substr(14, 2));

    if (month < 1 || month > 12 || day < 1 || day > 31 || hour > 23 || minute > 59)
    {
        return false;
    }
    return true;
}