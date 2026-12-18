import { useState } from "react";
import { StaffCard } from "./components/StaffCard";
import { StaffForm } from "./components/StaffForm";
import type { NewStaffMember, StaffMember } from "./types";

const initialStaff: StaffMember[] = [
  {
    id: "doc-1",
    type: "therapist",
    fullName: "Иванов Сергей Петрович",
    cabinet: 204,
    isAvailable: true,
    district: "Участок №4",
  },
  {
    id: "doc-2",
    type: "specialist",
    fullName: "Смирнова Анна Олеговна",
    cabinet: 312,
    isAvailable: true,
    specialty: "Невролог",
  },
  {
    id: "doc-3",
    type: "diagnostician",
    fullName: "Волков Алексей Николаевич",
    cabinet: 118,
    isAvailable: false,
    equipment: "УЗИ-сканер",
  },
];

export default function App() {
  const [staffList, setStaffList] = useState<StaffMember[]>(initialStaff);

  function handleAdd(draft: NewStaffMember) {
    const id = `doc-${Date.now()}`;
    const created: StaffMember = { ...draft, id };
    setStaffList((prev) => [...prev, created]);
  }

  return (
    <main className="catalog">
      <StaffForm onAdd={handleAdd} />
      {staffList.map((member) => (
        <StaffCard key={member.id} staff={member} />
      ))}
    </main>
  );
}