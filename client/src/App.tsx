import { useEffect, useMemo, useState } from "react";
import { StaffCard } from "./components/StaffCard";
import { StaffForm } from "./components/StaffForm";
import { useFetch } from "./hooks/useFetch";
import type { NewStaffMember, StaffMember } from "./types";

const collator = new Intl.Collator("ru");

export default function App() {
  const { data, loading, error } = useFetch<StaffMember[]>("/staff.json");
  const [extraStaff, setExtraStaff] = useState<StaffMember[]>([]);
  const [search, setSearch] = useState("");

  useEffect(() => {
    if (data) {
      setExtraStaff([]);
    }
  }, [data]);

  function handleAdd(draft: NewStaffMember) {
    const created: StaffMember = { ...draft, id: `doc-${Date.now()}` };
    setExtraStaff((prev) => [...prev, created]);
  }

  const visibleStaff = useMemo(() => {
    const query = search.trim().toLowerCase();
    const combined = [...(data ?? []), ...extraStaff];

    return combined
      .filter((member) => {
        if (!query) return true;
        return (
          member.fullName.toLowerCase().includes(query) ||
          String(member.cabinet).includes(query)
        );
      })
      .sort((a, b) => {
        const byName = collator.compare(a.fullName, b.fullName);
        if (byName !== 0) return byName;
        return a.cabinet - b.cabinet;
      });
  }, [data, extraStaff, search]);

  if (loading) return <p>Загрузка…</p>;
  if (error) return <p>Ошибка: {error}</p>;

  return (
    <main className="catalog">
      <StaffForm onAdd={handleAdd} />

      <div className="search-box">
        <label>
          Поиск сотрудника
          <input
            type="search"
            value={search}
            onChange={(e) => setSearch(e.target.value)}
            placeholder="ФИО или кабинет"
          />
        </label>
      </div>

      {visibleStaff.length === 0 ? (
        <p>Ничего не найдено</p>
      ) : (
        visibleStaff.map((member) => <StaffCard key={member.id} staff={member} />)
      )}
    </main>
  );
}