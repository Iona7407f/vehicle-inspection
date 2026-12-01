#ifndef VEHICLE_IMSPECTION_INSPECTIONSYSTEM_H
#define VEHICLE_IMSPECTION_INSPECTIONSYSTEM_H
#include <iostream>
#include <vector>
#include <cstdint>
#include "InspectionAppointment.h"
#include <fstream>

class InspectionSystem
{
private:
    std::vector <InspectionAppointment> appointments;
    std::uint32_t next_id = 1;
public:
    std::uint32_t CreateAppointment(const Car &car, std::string date_time);
    InspectionAppointment* FindAppointment(std::uint32_t id);
    void PrintAppointments() const;
    std::vector<std::uint32_t> FindAppointmentByGovNumber(const std::string& number_plate) const;
    void SortByDate();
    bool SaveToFile(const std::string&) const;
    bool LoadFromFile(const std::string& path);
    static bool CheckDateTime(const std::string& value);
};


#endif //VEHICLE_IMSPECTION_INSPECTIONSYSTEM_H
