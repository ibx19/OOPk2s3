import { useMemo, useState } from "react";
import { ApiError, api } from "./api/ApiClient";
import { ErrorBoundary } from "./components/ErrorBoundary";
import { StaffCard } from "./components/StaffCard";
import { StaffForm } from "./components/StaffForm";
import { useFetch } from "./hooks/useFetch";
import type { NewStaffMember, StaffMember } from "./types";

type RoleFilter = "all" | StaffMember["type"];

const collator = new Intl.Collator("ru");

function StaffCatalog() {
  const { data, loading, error, reload } = useFetch<StaffMember[]>("/api/staff");
  const [search, setSearch] = useState("");
  const [role, setRole] = useState<RoleFilter>("all");
  const [onlyAvailable, setOnlyAvailable] = useState(false);
  const [submitError, setSubmitError] = useState<string | null>(null);

  async function handleAdd(draft: NewStaffMember) {
    setSubmitError(null);
    try {
      await api.post<StaffMember, NewStaffMember>("/api/staff", draft);
      reload();
    } catch (e: unknown) {
      const msg =
        e instanceof ApiError
          ? `${e.code ? `[${e.code}] ` : ""}${e.message}`
          : "Не удалось сохранить сотрудника";
      setSubmitError(msg);
      throw e;
    }
  }

  const visible = useMemo(() => {
    const q = search.trim().toLowerCase();
    return (data ?? [])
      .filter((m) => {
        if (role !== "all" && m.type !== role) return false;
        if (onlyAvailable && !m.isAvailable) return false;
        if (!q) return true;
        return m.fullName.toLowerCase().includes(q) || String(m.cabinet).includes(q);
      })
      .sort((a, b) => collator.compare(a.fullName, b.fullName) || a.cabinet - b.cabinet);
  }, [data, search, role, onlyAvailable]);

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
      {submitError && <p className="error">{submitError}</p>}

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