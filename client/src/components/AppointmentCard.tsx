import type { Appointment } from "../types";

export function AppointmentCard({ appointment }: { appointment: Appointment }) {
  return (
    <article className="card">
      <h2>{appointment.patientName}</h2>
      <p>Врач: {appointment.doctorName} ({appointment.specialty})</p>
      <p>Время: {appointment.timeSlot} • Каб. {appointment.cabinet}</p>
    </article>
  );
}