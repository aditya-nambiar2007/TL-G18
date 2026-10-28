export const isConfiguredAdmin = email =>
  typeof email === "string" &&
  (process.env.ADMINS || "")
    .split(",")
    .some(admin => admin.trim().toLowerCase() === email.trim().toLowerCase());
