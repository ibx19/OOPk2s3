#pragma once
#include <string>

class MedicalStaff {
public:
    MedicalStaff(std::string id, std::string fullName, std::string specialty,
                 int cabinet, bool isAvailable = true);
    virtual ~MedicalStaff() = default;

    const std::string& id()        const noexcept { return id_; }
    const std::string& fullName()  const noexcept { return fullName_; }
    const std::string& specialty() const noexcept { return specialty_; }
    int cabinet()                  const noexcept { return cabinet_; }
    bool isAvailable()             const noexcept { return isAvailable_; }

    void closeAppointmentSlot();
    void openAppointmentSlot();

    virtual std::string role() const = 0;
    virtual int appointmentDurationMinutes() const = 0;
    virtual std::string describe() const;

protected:
    std::string id_;
    std::string fullName_;
    std::string specialty_;
    int cabinet_ = 0;
    bool isAvailable_ = true;

private:
    void validate() const;
};

class Therapist final : public MedicalStaff {
public:
    Therapist(std::string id, std::string fullName, int cabinet,
              int district, bool isAvailable = true);

    int district() const noexcept { return district_; }
    std::string role() const override { return "therapist"; }
    int appointmentDurationMinutes() const override { return 15; }
    std::string describe() const override;

private:
    int district_;
};

class Specialist final : public MedicalStaff {
public:
    Specialist(std::string id, std::string fullName, std::string specialty,
               int cabinet, bool isAvailable = true);

    std::string role() const override { return "specialist"; }
    int appointmentDurationMinutes() const override { return 30; }
    std::string describe() const override;
};

class Diagnostician final : public MedicalStaff {
public:
    Diagnostician(std::string id, std::string fullName, std::string specialty,
                  int cabinet, std::string equipment, bool isAvailable = true);

    const std::string& equipment() const noexcept { return equipment_; }
    std::string role() const override { return "diagnostician"; }
    int appointmentDurationMinutes() const override { return 45; }
    std::string describe() const override;

private:
    std::string equipment_;
};
