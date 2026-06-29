# GlowAdmin Cosmetics — Fixes & Changes

## What was broken

1. **Products were stored in a text file, not the database.**
   `ProductManager` read/wrote `products.txt` directly, while every other
   manager (Users, Customers, Orders, Appointments) used the real SQLite
   database (`cosmetic.db`). The `Products` table that `Database.cpp`
   created also didn't even have the right columns (no Brand, Category,
   ExpiryDate), so it was unused dead code.

2. **Orders never actually reduced stock.**
   `OrderManager::createOrder` ran
   `UPDATE Products SET Stock = Stock - ? WHERE ProductID = ?`
   against the SQLite table — but since real product data lived in
   `products.txt`, that update silently did nothing. Stock shown to
   admins/managers never changed after a sale.

3. **Customers had nowhere to go after logging in.**
   `login.html` redirected Customer accounts to `customer.html`, but that
   file didn't exist in the project.

## What was fixed

- **`Database.cpp`**: `Products` table now has `Brand`, `Category`, and
  `ExpiryDate` columns, and seeds a few sample products on first run.
- **`ProductManager.h` / `.cpp`**: completely rewritten to use SQLite
  (same pattern as `CustomerManager`/`OrderManager`/etc.), with
  line-by-line comments. The public function signatures didn't change,
  so `main.cpp` needed no changes there.
- **`Product.h` / `.cpp`**: removed the now-unused `toFileString()` —
  it was only needed for the old text-file format.
- **`main.cpp`**: added `GET /customers/by-user/:userId`, used by the new
  customer dashboard to find its own `customerId` right after login
  (the login response only contains `userId` and `role`).
- **`public/customer.html`** (new): a customer dashboard with three tabs —
  browse products, view my orders, and book/view appointments. Matches
  the existing pink "GlowAdmin Cosmetics" visual style used on the
  login/admin/manager pages.
- **`public/index.html`**: redesigned to match the pink branding (it was
  previously a plain, unstyled Bootstrap page that looked like a
  different app) and now links to the login page instead of duplicating
  product-management UI.
- **Removed clutter**: `products.txt` (no longer used), the old
  `server.exe` Windows binary, and `compile.log` were dropped from the
  project folder. `sqlite3.o` was also removed — it's a build artifact,
  not source, and gets regenerated automatically when you build.

## How to build (Windows / MinGW, matching your original setup)

```
g++ -std=c++17 -O2 -c sqlite3.c -o sqlite3.o
g++ -std=c++17 -O2 main.cpp Database.cpp ProductManager.cpp Product.cpp ^
    UserManager.cpp CustomerManager.cpp AppointmentManager.cpp OrderManager.cpp ^
    sqlite3.o -o server.exe -lws2_32
```

(On Linux/macOS, drop `-lws2_32` and use `gcc -c sqlite3.c -o sqlite3.o`
for the SQLite step, then link with `g++ ... -lpthread -ldl`.)

Run `server.exe` (or `./server` on Linux/macOS) from the project folder
so it can find `cosmetic.db` and the `public/` folder. Then visit:

- `http://localhost:8080/` — landing page
- `http://localhost:8080/login` — sign in as Admin / Manager / Customer

Default accounts (seeded automatically on first run):

| Username | Password    | Role     |
|----------|-------------|----------|
| admin    | admin123    | Admin    |
| manager  | manager123  | Manager  |
| customer | customer123 | Customer |

**Note:** if you log in as `customer` straight away, you'll see a message
asking a manager to finish your profile — that's expected, because the
seeded `customer` login has no row yet in the `Customers` table. Log in
as `manager` first and use the "Customers" tab to create a customer
profile (this links a login account to a `Customers` row with a full
name, phone, and gender). After that, log back in as that customer to
see the dashboard fully populated.

## Tested

The backend was compiled and run end-to-end during this fix (Linux build,
same C++ source) to confirm:
- Products persist correctly across add/edit/delete via SQLite.
- Placing an order correctly decreases the matching product's stock.
- Customer profile lookup, appointment booking, and order history all
  return correct data through the new `customer.html` dashboard.

## New in this update

1. **Bug fix: missing `#include "sqlite3.h"` in `main.cpp`.**
   `main.cpp` calls `sqlite3_open`, `sqlite3_prepare_v2`, etc. directly in
   several routes (categories, logs, analytics, CSV exports), but never
   included the SQLite header — the project didn't actually compile as
   uploaded. Added the missing `#include "sqlite3.h"` at the top of
   `main.cpp`.

2. **Monthly/yearly sales chart.** New backend endpoint:

   ```
   GET /analytics/sales-summary?year=2026
   ```
   Returns total revenue and order count broken down by month for the
   requested year (all 12 months always included, even with 0 sales),
   plus a yearly totals array covering every year that has any orders,
   and the list of years available for the dropdown. Defaults to the
   current year if `?year=` is omitted.

   On the **Admin** and **Manager** dashboards, the Analytics tab now has
   a "Sales Summary" panel with:
   - A Monthly/Yearly toggle.
   - A year picker (only shown in Monthly view).
   - A bar chart (same plain CSS bar style as the existing 7-day chart —
     no external charting library needed).
   - A table with the same numbers, used both on-screen and for printing.

3. **Print / Save as PDF.** A "🖨️ Print / Save PDF" button on the Sales
   Summary panel fills a hidden, print-only report section and calls
   `window.print()`. A `@media print` CSS rule hides the sidebar, topbar,
   and buttons so only the report itself prints. From the browser's print
   dialog, choosing "Save as PDF" as the destination produces a PDF —
   no extra library or internet connection required.

4. **English / Khmer language switch.** New shared file
   `public/js/i18n.js` holds a small dictionary (`{ en: "...", km: "..." }`
   per key) and an `applyLanguage()` function that walks every element
   with a `data-i18n` / `data-i18n-placeholder` / `data-i18n-title`
   attribute and swaps its text. A 🇰🇭/🇬🇧 toggle button sits in the topbar
   of both `admin.html` and `manager.html`. The chosen language is saved
   in `sessionStorage` (and preserved across logout) so it stays the same
   while navigating tabs. To add a new translatable string anywhere:
   ```html
   <span data-i18n="myKey">Fallback English text</span>
   ```
   then add `myKey: { en: "...", km: "..." }` to `i18n.js`.

5. **Manager dashboard: new Analytics tab.** `manager.html` previously had
   no analytics section at all — only `admin.html` did. Managers can now
   see the same Sales Summary chart/print panel from their own sidebar.
