import { useEffect, useMemo, useState } from "react";
import { ErrorBoundary } from "./components/ErrorBoundary";
import { StaffCard } from "./components/StaffCard";
import { StaffForm } from "./components/StaffForm";
import { useFetch } from "./hooks/useFetch";
import type { NewStaffMember, StaffMember } from "./types";

type RoleFilter = "all" | StaffMember["type"];

const collator = new Intl.Collator("ru");

function StaffCatalog() {
  const { data, loading, error, reload } = useFetch<StaffMember[]>("/staff.json");
  const [extra, setExtra] = useState<StaffMember[]>([]);
  const [search, setSearch] = useState("");
  const [role, setRole] = useState<RoleFilter>("all");
  const [onlyAvailable, setOnlyAvailable] = useState(false);

  useEffect(() => {
    if (data) setExtra([]);
  }, [data]);

  function handleAdd(draft: NewStaffMember) {
    setExtra((prev) => [...prev, { ...draft, id: `doc-${Date.now()}` }]);
  }

  const visible = useMemo(() => {
    const q = search.trim().toLowerCase();
    return [...(data ?? []), ...extra]
      .filter((m) => {
        if (role !== "all" && m.type !== role) return false;
        if (onlyAvailable && !m.isAvailable) return false;
        if (!q) return true;
        return m.fullName.toLowerCase().includes(q) || String(m.cabinet).includes(q);
      })
      .sort((a, b) => collator.compare(a.fullName, b.fullName) || a.cabinet - b.cabinet);
  }, [data, extra, search, role, onlyAvailable]);

  if (loading) return <p>Загрузка…</p>;
  if (error) {
    return (
      <div className="error-box">
        <p>Ошибка: {error}</p>
        <button type="button" onClick={reload}>
          Повторить загрузку
        </button>
      </div>
    );
  }

  return (
    <main className="catalog">
      <StaffForm onAdd={handleAdd} />

      <div className="filters">
        <label>
          Поиск
          <input
            type="search"
            value={search}
            onChange={(e) => setSearch(e.target.value)}
            placeholder="ФИО или кабинет"
          />
        </label>

        <label>
          Тип
          <select value={role} onChange={(e) => setRole(e.target.value as RoleFilter)}>
            <option value="all">Все</option>
            <option value="therapist">Терапевт</option>
            <option value="specialist">Специалист</option>
            <option value="diagnostician">Диагност</option>
          </select>
        </label>

        <label>
          <input
            type="checkbox"
            checked={onlyAvailable}
            onChange={(e) => setOnlyAvailable(e.target.checked)}
          />
          Только ведут приём
        </label>
      </div>

      {visible.length === 0 ? (
        <p>Ничего не найдено</p>
      ) : (
        visible.map((member) => <StaffCard key={member.id} staff={member} />)
      )}
    </main>
  );
}

export default function App() {
  return (
    <ErrorBoundary>
      <StaffCatalog />
    </ErrorBoundary>
  );
}