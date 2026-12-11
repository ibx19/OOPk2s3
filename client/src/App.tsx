import { AppointmentCard } from "./components/AppointmentCard";
import type { Appointment } from "./types";

const appointments: Appointment[] = [
    {
        id: "app-1",
        patientName: "Иванов Алексей",
        doctorName: "Смирнова Е. В.",
        specialty: "Терапевт",
        timeSlot: "2026-12-15 09:00",
        cabinet: "101",
    },
    {
        id: "app-2",
        patientName: "Петрова Мария",
        doctorName: "Смирнова Е. В.",
        specialty: "Терапевт",
        timeSlot: "2026-12-15 09:30",
        cabinet: "101",
    },
    {
        id: "app-3",
        patientName: "Сидоров Дмитрий",
        doctorName: "Волков А. Н.",
        specialty: "Хирург",
        timeSlot: "2026-12-15 10:00",
        cabinet: "204",
    },
    {
        id: "app-4",
        patientName: "Козлова Анна",
        doctorName: "Орлова И. С.",
        specialty: "Невролог",
        timeSlot: "2026-12-15 10:30",
        cabinet: "305",
    },
    {
        id: "app-5",
        patientName: "Морозов Павел",
        doctorName: "Волков А. Н.",
        specialty: "Хирург",
        timeSlot: "2026-12-15 11:00",
        cabinet: "204",
    },
];

export default function App() {
    return (
        <main className= "catalog" >
        {
            appointments.map((appointment) => (
                <AppointmentCard key= { appointment.id } appointment = { appointment } />
      ))
        }
        </main>
  );
}