import { StaffCard } from "./components/StaffCard";
import type { StaffMember } from "./types";

const staffList: StaffMember[] = [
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
  return (
    <main className="catalog">
      {staffList.map((member) => (
        <StaffCard key={member.id} staff={member} />
      ))}
    </main>
  );
}