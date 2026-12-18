import { useState, type FormEvent } from "react";
import type { NewStaffMember, StaffMember } from "../types";

type StaffType = StaffMember["type"];

type Draft = {
  type: StaffType;
  fullName: string;
  cabinet: string;
  isAvailable: boolean;
  district: string;
  specialty: string;
  equipment: string;
};

type DraftErrors = Partial<Record<keyof Draft, string>>;

const initialDraft: Draft = {
  type: "therapist",
  fullName: "",
  cabinet: "204",
  isAvailable: true,
  district: "",
  specialty: "",
  equipment: "",
};

function validate(draft: Draft): DraftErrors {
  const errors: DraftErrors = {};
  const name = draft.fullName.trim();

  if (!name) {
    errors.fullName = "Укажите ФИО";
  } else if (name.length < 2 || name.length > 100) {
    errors.fullName = "ФИО должно быть от 2 до 100 символов";
  }

  const cabinetNum = Number(draft.cabinet);
  if (!Number.isInteger(cabinetNum) || cabinetNum < 100 || cabinetNum > 599) {
    errors.cabinet = "Кабинет должен быть числом от 100 до 599";
  }

  if (draft.type === "therapist" && !draft.district.trim()) {
    errors.district = "Укажите участок";
  }
  if (draft.type === "specialist" && !draft.specialty.trim()) {
    errors.specialty = "Укажите профиль/специализацию";
  }
  if (draft.type === "diagnostician" && !draft.equipment.trim()) {
    errors.equipment = "Укажите оборудование";
  }

  return errors;
}

export function StaffForm({
  onAdd,
}: {
  onAdd: (item: NewStaffMember) => void | Promise<void>;
}) {
  const [form, setForm] = useState<Draft>(initialDraft);
  const [errors, setErrors] = useState<DraftErrors>({});
  const [submitting, setSubmitting] = useState(false);

  function setField<K extends keyof Draft>(field: K, value: Draft[K]) {
    setForm((prev) => ({ ...prev, [field]: value }));
    setErrors((prev) => ({ ...prev, [field]: undefined }));
  }

  async function handleSubmit(event: FormEvent<HTMLFormElement>) {
    event.preventDefault();
    const found = validate(form);
    setErrors(found);
    if (Object.keys(found).length > 0) return;

    const base = {
      fullName: form.fullName.trim(),
      cabinet: Number(form.cabinet),
      isAvailable: form.isAvailable,
    };

    const payload: NewStaffMember =
      form.type === "therapist"
        ? { ...base, type: "therapist", district: form.district.trim() }
        : form.type === "specialist"
          ? { ...base, type: "specialist", specialty: form.specialty.trim() }
          : { ...base, type: "diagnostician", equipment: form.equipment.trim() };

    setSubmitting(true);
    try {
      await onAdd(payload);
      setForm(initialDraft);
      setErrors({});
    } finally {
      setSubmitting(false);
    }
  }

  const hasErrors = Object.values(errors).some(Boolean);

  return (
    <form className="staff-form" onSubmit={handleSubmit} noValidate>
      <div>
        <label>
          Тип сотрудника
          <select
            value={form.type}
            onChange={(e) => setField("type", e.target.value as StaffType)}
          >
            <option value="therapist">Терапевт</option>
            <option value="specialist">Специалист</option>
            <option value="diagnostician">Диагност</option>
          </select>
        </label>
      </div>

      <div>
        <label>
          ФИО
          <input
            type="text"
            value={form.fullName}
            onChange={(e) => setField("fullName", e.target.value)}
          />
        </label>
        {errors.fullName && <p className="error">{errors.fullName}</p>}
      </div>

      <div>
        <label>
          Кабинет
          <input
            type="number"
            value={form.cabinet}
            onChange={(e) => setField("cabinet", e.target.value)}
          />
        </label>
        {errors.cabinet && <p className="error">{errors.cabinet}</p>}
      </div>

      {form.type === "therapist" && (
        <div>
          <label>
            Участок
            <input
              type="text"
              value={form.district}
              onChange={(e) => setField("district", e.target.value)}
            />
          </label>
          {errors.district && <p className="error">{errors.district}</p>}
        </div>
      )}

      {form.type === "specialist" && (
        <div>
          <label>
            Профиль
            <input
              type="text"
              value={form.specialty}
              onChange={(e) => setField("specialty", e.target.value)}
            />
          </label>
          {errors.specialty && <p className="error">{errors.specialty}</p>}
        </div>
      )}

      {form.type === "diagnostician" && (
        <div>
          <label>
            Оборудование
            <input
              type="text"
              value={form.equipment}
              onChange={(e) => setField("equipment", e.target.value)}
            />
          </label>
          {errors.equipment && <p className="error">{errors.equipment}</p>}
        </div>
      )}

      <div>
        <label>
          <input
            type="checkbox"
            checked={form.isAvailable}
            onChange={(e) => setField("isAvailable", e.target.checked)}
          />
          Ведёт приём
        </label>
      </div>

      <button type="submit" disabled={submitting || hasErrors}>
        {submitting ? "Сохранение..." : "Добавить"}
      </button>
    </form>
  );
}