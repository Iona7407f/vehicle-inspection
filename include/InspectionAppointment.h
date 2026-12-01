#ifndef VEHICLE_IMSPECTION_INSPECTIONAPPOINTMENT_H
#define VEHICLE_IMSPECTION_INSPECTIONAPPOINTMENT_H
#include "InspectionItem.h"
#include <cstdint>
#include "Car.h"
#include <string>
#include <vector>
#include <ostream>


enum class AppointmentStatus {booked, accepted, cancelled, processing, completed, document_issued };

enum class InspectionDecision {pending, approved, rejected};

class InspectionAppointment {
private:
    uint32_t ID_registration;
    Car vehicle;
    std::string date_time;
    AppointmentStatus appointment_stage;
    std::vector<InspectionItem> inspection_items;
    InspectionDecision inspection_decision = InspectionDecision::pending;
public:
    InspectionAppointment(uint32_t ID_registration, Car vehicle, std::string date_time);
    bool AcceptVehicle();
    bool CancelAppointment();
    bool StartInspection();
    bool RecordItemResult(std::size_t index, bool passed);
    bool CompleteInspection();
    bool IssueDocument();
    void PrintDocument() const;
    std::uint32_t GetID() const;
    void PrintSummary() const;
    std::string GetGovNumber() const;
    std::string GetDateTime() const;
    void PrintInspectionItems() const;
    AppointmentStatus GetStage() const;
    void Save(std::ostream& output) const;
    static bool Load (std::istream& input, InspectionAppointment& appointment);
};



#endif //VEHICLE_IMSPECTION_INSPECTIONAPPOINTMENT_H