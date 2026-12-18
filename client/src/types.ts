export type StaffMember =
  | {
      id: string;
      type: "therapist";
      fullName: string;
      cabinet: number;
      isAvailable: boolean;
      district: string;
    }
  | {
      id: string;
      type: "specialist";
      fullName: string;
      cabinet: number;
      isAvailable: boolean;
      specialty: string;
    }
  | {
      id: string;
      type: "diagnostician";
      fullName: string;
      cabinet: number;
      isAvailable: boolean;
      equipment: string;
    };

export type NewStaffMember =
  | {
      type: "therapist";
      fullName: string;
      cabinet: number;
      isAvailable: boolean;
      district: string;
    }
  | {
      type: "specialist";
      fullName: string;
      cabinet: number;
      isAvailable: boolean;
      specialty: string;
    }
  | {
      type: "diagnostician";
      fullName: string;
      cabinet: number;
      isAvailable: boolean;
      equipment: string;
    };