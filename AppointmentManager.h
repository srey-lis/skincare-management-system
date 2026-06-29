#ifndef APPOINTMENT_MANAGER_H
#define APPOINTMENT_MANAGER_H

#include <string>
#include <vector>
using namespace std;

struct AppointmentInfo {
    int appointmentId;
    int customerId;
    string appointmentDate;
    string status;
};

class AppointmentManager {
public:
    bool addAppointment(int customerId, string appointmentDate);
    bool updateStatus(int appointmentId, string status);
    bool deleteAppointment(int appointmentId);
    vector<AppointmentInfo> getAllAppointments();
    vector<AppointmentInfo> getAppointmentsByCustomer(int customerId);
};

#endif