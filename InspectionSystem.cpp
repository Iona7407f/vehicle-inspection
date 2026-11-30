#include "InspectionSystem.h"
#include "InspectionAppointment.h"
#include <fstream>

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