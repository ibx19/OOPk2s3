export type ApiErrorBody = {
  code?: "VALIDATION" | "NOT_FOUND" | "CONFLICT" | "INTERNAL" | string;
  message?: string;
  field?: string;
};

export class ApiError extends Error {
  readonly status: number;
  readonly code?: string;
  readonly field?: string;

  constructor(status: number, message: string, code?: string, field?: string) {
    super(message);
    this.name = "ApiError";
    this.status = status;
    this.code = code;
    this.field = field;
  }
}

export class ApiClient {
  readonly #baseUrl: string;

  constructor(baseUrl: string) {
    this.#baseUrl = baseUrl.replace(/\/$/, "");
  }

  private async request<T>(path: string, init: RequestInit): Promise<T> {
    const normalizedPath = path.startsWith("/") ? path : `/${path}`;
    const response = await fetch(`${this.#baseUrl}${normalizedPath}`, init);

    if (!response.ok) {
      let body: ApiErrorBody | undefined;
      try {
        body = (await response.json()) as ApiErrorBody;
      } catch {
        // Если сервер вернул не JSON, оставим fallback по статусу
      }

      const message =
        body?.message ||
        `Запрос ${normalizedPath} завершился с кодом ${response.status}`;
      throw new ApiError(response.status, message, body?.code, body?.field);
    }

    if (response.status === 204) {
      return undefined as T;
    }

    return (await response.json()) as T;
  }

  get<T>(path: string, signal?: AbortSignal): Promise<T> {
    return this.request<T>(path, { method: "GET", signal });
  }

  post<TResponse, TBody>(
    path: string,
    payload: TBody,
    signal?: AbortSignal,
  ): Promise<TResponse> {
    return this.request<TResponse>(path, {
      method: "POST",
      headers: { "Content-Type": "application/json" },
      body: JSON.stringify(payload),
      signal,
    });
  }
}

const envBaseUrl = (import.meta.env.VITE_API_BASE_URL as string | undefined) ?? "";
export const api = new ApiClient(envBaseUrl);