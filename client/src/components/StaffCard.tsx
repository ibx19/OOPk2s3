import type { StaffMember } from "../types";

function assertNever(value: never): never {
  throw new Error(`Необработанный тип сотрудника: ${JSON.stringify(value)}`);
}

function renderRoleInfo(staff: StaffMember) {
  switch (staff.type) {
    case "therapist":
      return <p>Участок: {staff.district}</p>;
    case "specialist":
      return <p>Профиль: {staff.specialty}</p>;
    case "diagnostician":
      return <p>Оборудование: {staff.equipment}</p>;
    default:
      return assertNever(staff);
  }
}

export function StaffCard({ staff }: { staff: StaffMember }) {
  return (
    <article className="card">
      <h2>{staff.fullName}</h2>
      <p>
        Кабинет: {staff.cabinet} • {staff.isAvailable ? "Ведёт приём" : "Недоступен"}
      </p>
      {renderRoleInfo(staff)}
    </article>
  );
}