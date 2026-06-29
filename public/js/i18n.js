// =============================================================
// i18n.js — tiny English/Khmer translation engine
// =============================================================
// How it works:
//   1. Every piece of text that should be translatable gets a
//      data-i18n="someKey" attribute in the HTML.
//   2. The "dictionary" object below maps each key to its English
//      and Khmer text.
//   3. applyLanguage() walks every element with data-i18n and swaps
//      its text for whichever language is active.
//   4. The active language is remembered in sessionStorage so it
//      stays the same while you click around the dashboard tabs
//      (sessionStorage clears on logout, same as the rest of the app).
//
// To add a new translatable string anywhere in admin.html or
// manager.html:
//   <span data-i18n="myNewKey">Fallback English text</span>
// then add:  myNewKey: { en: "...", km: "..." }  to the dictionary.
// For placeholders/titles instead of inner text, use
// data-i18n-placeholder="myKey" or data-i18n-title="myKey".
// =============================================================

const i18nDictionary = {
    // ---- Sidebar / nav (shared) ----
    brandAdminPanel:      { en: "Admin Panel",            km: "ផ្ទាំងគ្រប់គ្រងអភិបាល" },
    brandManagerPanel:    { en: "Manager Panel",          km: "ផ្ទាំងគ្រប់គ្រងអ្នកគ្រប់គ្រង" },
    navDashboard:         { en: "Dashboard",              km: "ផ្ទាំងគ្រប់គ្រង" },
    navManagers:          { en: "Manager Accounts",       km: "គណនីអ្នកគ្រប់គ្រង" },
    navCategories:        { en: "Product Categories",     km: "ប្រភេទផលិតផល" },
    navAnalytics:         { en: "Analytics",              km: "វិភាគទិន្នន័យ" },
    navExport:            { en: "Export Data",            km: "នាំចេញទិន្នន័យ" },
    navLogs:              { en: "Activity Logs",          km: "កំណត់ហេតុសកម្មភាព" },
    navCustomers:         { en: "Customers",              km: "អតិថិជន" },
    navProducts:          { en: "Products",               km: "ផលិតផល" },
    navAppointments:      { en: "Appointments",           km: "ការណាត់ជួប" },
    navOrders:            { en: "Manage Orders",          km: "គ្រប់គ្រងការបញ្ជាទិញ" },
    navSection_overview:  { en: "Overview",                km: "ទិដ្ឋភាពទូទៅ" },
    navSection_mgmt:      { en: "Management",              km: "ការគ្រប់គ្រង" },
    navSection_reports:   { en: "Reports",                 km: "របាយការណ៍" },
    sidebarSignedInAdmin: { en: "Signed in as",            km: "បានចូលជា" },
    sidebarWelcome:       { en: "Welcome back,",           km: "សូមស្វាគមន៍ការត្រឡប់មកវិញ" },
    logout:               { en: "Logout",                  km: "ចេញពីប្រព័ន្ធ" },

    // ---- Topbar titles / subtitles ----
    title_overview:       { en: "Dashboard Overview",      km: "ទិដ្ឋភាពទូទៅនៃផ្ទាំងគ្រប់គ្រង" },
    sub_overview:         { en: "System-wide stats and quick summary.", km: "ស្ថិតិទូទាំងប្រព័ន្ធ និងសេចក្តីសង្ខេបរហ័ស។" },
    title_managers:       { en: "Manager Accounts",        km: "គណនីអ្នកគ្រប់គ្រង" },
    sub_managers:         { en: "Create and remove manager logins.", km: "បង្កើត និងលុបគណនីចូលរបស់អ្នកគ្រប់គ្រង។" },
    title_categories:     { en: "Product Categories",      km: "ប្រភេទផលិតផល" },
    sub_categories:       { en: "Add, rename or delete product categories.", km: "បញ្ចូល ប្តូរឈ្មោះ ឬលុបប្រភេទផលិតផល។" },
    title_analytics:      { en: "Analytics & Reports",     km: "វិភាគទិន្នន័យ និងរបាយការណ៍" },
    sub_analytics:        { en: "Revenue, best sellers and top customers.", km: "ប្រាក់ចំណូល ផលិតផលលក់ដាច់ និងអតិថិជនកំពូល។" },
    title_export:         { en: "Export Data",             km: "នាំចេញទិន្នន័យ" },
    sub_export:           { en: "Download orders and customer data as CSV.", km: "ទាញយកទិន្នន័យការបញ្ជាទិញ និងអតិថិជនជា CSV។" },
    title_logs:           { en: "Activity Logs",           km: "កំណត់ហេតុសកម្មភាព" },
    sub_logs:             { en: "See who logged in and what was changed.", km: "មើលថាអ្នកណាបានចូល និងអ្វីដែលបានផ្លាស់ប្តូរ។" },

    // ---- Overview stat cards ----
    statTotalProducts:    { en: "Total Products",          km: "ផលិតផលសរុប" },
    statLowStock:         { en: "Low Stock Items",          km: "ផលិតផលនៅសល់តិច" },
    statManagers:         { en: "Managers",                 km: "អ្នកគ្រប់គ្រង" },
    statCustomers:        { en: "Total Customers",          km: "អតិថិជនសរុប" },
    statAllTimeRevenue:   { en: "All-time Revenue",         km: "ប្រាក់ចំណូលសរុបគ្រប់ពេល" },
    statMonthRevenue:     { en: "Revenue This Month",       km: "ប្រាក់ចំណូលប្រចាំខែនេះ" },
    statTotalOrders:      { en: "Total Orders",             km: "ការបញ្ជាទិញសរុប" },
    tagProducts:          { en: "Products",                 km: "ផលិតផល" },
    tagAlert:             { en: "Alert",                    km: "ការប្រកាស" },
    tagStaff:             { en: "Staff",                    km: "បុគ្គលិក" },
    tagCustomers:         { en: "Customers",                km: "អតិថិជន" },
    tagRevenue:           { en: "Revenue",                  km: "ប្រាក់ចំណូល" },
    tagThisMonth:         { en: "This Month",                km: "ខែនេះ" },
    tagOrders:            { en: "Orders",                    km: "ការបញ្ជាទិញ" },
    tagAllTime:           { en: "All Time",                  km: "គ្រប់ពេល" },

    // ---- Managers tab ----
    placeholderUsername:  { en: "Username",                 km: "ឈ្មោះអ្នកប្រើប្រាស់" },
    placeholderPassword:  { en: "Password",                 km: "ពាក្យសម្ងាត់" },
    btnAddManager:         { en: "+ Add Manager",            km: "+ បញ្ចូលអ្នកគ្រប់គ្រង" },
    thID:                  { en: "ID",                        km: "លេខសម្គាល់" },
    thUsername:            { en: "Username",                 km: "ឈ្មោះអ្នកប្រើប្រាស់" },
    thActions:             { en: "Actions",                   km: "សកម្មភាព" },
    emptyManagers:         { en: "No managers yet.",          km: "មិនទាន់មានអ្នកគ្រប់គ្រងនៅឡើយ។" },

    // ---- Categories tab ----
    placeholderCategory:  { en: "New category name e.g. Serum", km: "ឈ្មោះប្រភេទថ្មី ឧ. សេរ៉ូម" },
    btnAddCategory:        { en: "+ Add Category",            km: "+ បញ្ចូលប្រភេទ" },
    thCategoryName:        { en: "Category Name",             km: "ឈ្មោះប្រភេទ" },
    emptyCategories:       { en: "No categories yet.",        km: "មិនទាន់មានប្រភេទនៅឡើយ។" },

    // ---- Analytics tab: existing cards ----
    tagAllTimeRev:         { en: "All Time",                  km: "គ្រប់ពេល" },
    tagMonth:              { en: "Month",                     km: "ខែ" },
    statTotalRevenue:      { en: "Total Revenue",             km: "ប្រាក់ចំណូលសរុប" },
    statRevenueMonth:      { en: "Revenue This Month",        km: "ប្រាក់ចំណូលប្រចាំខែនេះ" },

    // ---- Sales chart (new) ----
    salesSummaryTitle:     { en: "Sales Summary",             km: "សេចក្តីសង្ខេបការលក់" },
    salesSummaryDesc:      { en: "Track total sales by month and by year.", km: "តាមដានការលក់សរុបតាមខែ និងតាមឆ្នាំ។" },
    viewMonthly:           { en: "Monthly (by year)",         km: "ប្រចាំខែ (តាមឆ្នាំ)" },
    viewYearly:            { en: "Yearly",                    km: "ប្រចាំឆ្នាំ" },
    selectYear:            { en: "Year:",                     km: "ឆ្នាំ:" },
    monthlySalesTitle:     { en: "Monthly Sales —",           km: "ការលក់ប្រចាំខែ —" },
    yearlySalesTitle:      { en: "Total Sales by Year",       km: "ការលក់សរុបតាមឆ្នាំ" },
    noSalesData:           { en: "No sales recorded for this period.", km: "មិនមានទិន្នន័យលក់សម្រាប់រយៈពេលនេះទេ។" },
    colMonth:              { en: "Month",                     km: "ខែ" },
    colYear:               { en: "Year",                      km: "ឆ្នាំ" },
    colRevenue:            { en: "Revenue",                   km: "ប្រាក់ចំណូល" },
    colOrders:             { en: "Orders",                    km: "ការបញ្ជាទិញ" },
    btnPrintReport:        { en: "Print / Save PDF",        km: "បញ្ចូលទៅម៉ាស៊ីនព្រីន / រក្សាទុក PDF" },

    // ---- Best selling / top customers ----
    bestSellingTitle:      { en: "Best Selling Products",  km: "ផលិតផលលក់ដាច់បំផុត" },
    thProduct:             { en: "Product",                   km: "ផលិតផល" },
    thBrand:               { en: "Brand",                      km: "ម៉ាក" },
    thUnitsSold:           { en: "Units Sold",                km: "ចំនួនលក់" },
    emptySales:            { en: "No sales data yet.",        km: "មិនទាន់មានទិន្នន័យលក់នៅឡើយ។" },
    topCustomersTitle:     { en: "Most Active Customers",   km: "អតិថិជនសកម្មបំផុត" },
    thCustomer:            { en: "Customer",                  km: "អតិថិជន" },
    thTotalSpent:          { en: "Total Spent",               km: "ចំណាយសរុប" },
    emptyOrders:           { en: "No order data yet.",        km: "មិនទាន់មានទិន្នន័យបញ្ជាទិញនៅឡើយ។" },

    // ---- Export tab ----
    exportDesc:            { en: "Download your data as CSV files. You can open these in Excel or Google Sheets.", km: "ទាញយកទិន្នន័យរបស់អ្នកជាឯកសារ CSV។ អ្នកអាចបើកវាក្នុង Excel ឬ Google Sheets។" },
    exportOrdersTitle:     { en: "Orders CSV",                 km: "ការបញ្ជាទិញ CSV" },
    exportOrdersDesc:      { en: "All orders with customer name, date, amount and status.", km: "ការបញ្ជាទិញទាំងអស់ជាមួយឈ្មោះអតិថិជន កាលបរិច្ឆេទ ចំនួន និងស្ថានភាព។" },
    exportCustomersTitle:  { en: "Customers CSV",              km: "អតិថិជន CSV" },
    exportCustomersDesc:   { en: "All customer profiles with name, phone, gender and username.", km: "ប្រវត្តិរូបអតិថិជនទាំងអស់ជាមួយឈ្មោះ លេខទូរស័ព្ទ ភេទ និងឈ្មោះអ្នកប្រើប្រាស់។" },
    downloadOrders:        { en: "Download orders.csv",     km: "ទាញយក orders.csv" },
    downloadCustomers:     { en: "Download customers.csv",  km: "ទាញយក customers.csv" },

    // ---- Activity logs tab ----
    refresh:               { en: "Refresh",                  km: "ផ្ទុកឡើងវិញ" },
    logsDesc:              { en: "Showing last 200 events. Logins, product changes and customer actions are all recorded.", km: "បង្ហាញ ២០០ ព្រឹត្តិការណ៍ចុងក្រោយ។ ការចូលប្រើ ការផ្លាស់ប្តូរផលិតផល និងសកម្មភាពអតិថិជនត្រូវបានកត់ត្រាទាំងអស់។" },
    thTime:                { en: "Time",                       km: "ពេលវេលា" },
    thUser:                { en: "User",                       km: "អ្នកប្រើប្រាស់" },
    thAction:              { en: "Action",                     km: "សកម្មភាព" },
    thDetail:              { en: "Detail",                     km: "ព័ត៌មានលម្អិត" },
    emptyLogs:             { en: "No activity recorded yet.",  km: "មិនទាន់មានសកម្មភាពត្រូវបានកត់ត្រានៅឡើយ។" },

    // ---- Manager dashboard tab ----
    welcomeBack:           { en: "Welcome back! Here's what's happening today.", km: "សូមស្វាគមន៍ការត្រឡប់មកវិញ! នេះជារឿងដែលកំពុងកើតឡើងថ្ងៃនេះ។" },
    subCustomers:          { en: "View and manage customer accounts.", km: "មើល និងគ្រប់គ្រងគណនីអតិថិជន។" },
    subProducts:           { en: "Track inventory and manage your catalog.", km: "តាមដានស្តុក និងគ្រប់គ្រងបញ្ជីផលិតផលរបស់អ្នក។" },
    subAppointments:       { en: "Book and manage customer appointments.", km: "កក់ និងគ្រប់គ្រងការណាត់ជួបអតិថិជន។" },
    subOrders:             { en: "View all orders and update their status.", km: "មើលការបញ្ជាទិញទាំងអស់ និងធ្វើបច្ចុប្បន្នភាពស្ថានភាព។" },
    recentOrders:          { en: "Recent Orders",              km: "ការបញ្ជាទិញថ្មីៗ" },
    viewAll:               { en: "View All →",                 km: "មើលទាំងអស់ →" },
    thOrder:               { en: "Order",                      km: "ការបញ្ជាទិញ" },
    thDate:                { en: "Date",                       km: "កាលបរិច្ឆេទ" },
    thTotal:               { en: "Total",                      km: "សរុប" },

    // ---- Print report header (shared) ----
    printReportTitle:      { en: "Great Glow Skincare — Sales Report", km: "Great Glow Skincare — របាយការណ៍លក់" },
    printGeneratedOn:      { en: "Generated on",               km: "បានបង្កើតនៅ" },
    printPeriod:           { en: "Period:",                    km: "រយៈពេល:" },
};

// Reads the saved language ("en" or "km"), defaulting to English.
function getCurrentLanguage() {
    return sessionStorage.getItem("lang") || "en";
}

// Swaps every translatable element on the page to the given language,
// remembers the choice, and updates the toggle button's own label.
function applyLanguage(lang) {
    sessionStorage.setItem("lang", lang);

    document.querySelectorAll("[data-i18n]").forEach(el => {
        const key = el.getAttribute("data-i18n");
        const entry = i18nDictionary[key];
        if (entry) el.textContent = entry[lang] || entry.en;
    });
    document.querySelectorAll("[data-i18n-placeholder]").forEach(el => {
        const key = el.getAttribute("data-i18n-placeholder");
        const entry = i18nDictionary[key];
        if (entry) el.placeholder = entry[lang] || entry.en;
    });
    document.querySelectorAll("[data-i18n-title]").forEach(el => {
        const key = el.getAttribute("data-i18n-title");
        const entry = i18nDictionary[key];
        if (entry) el.title = entry[lang] || entry.en;
    });

    const btn = document.getElementById("langToggleBtn");
    if (btn) btn.textContent = lang === "en" ? "🇰🇭 ខ្មែរ" : "🇬🇧 English";

    document.documentElement.lang = lang;

    // Let pages re-render anything built dynamically (e.g. chart bars,
    // table rows produced from JS) in the new language.
    document.dispatchEvent(new CustomEvent("languagechanged", { detail: { lang } }));
}

// Flips between "en" and "km" and re-applies.
function toggleLanguage() {
    const next = getCurrentLanguage() === "en" ? "km" : "en";
    applyLanguage(next);
}

// Looks up one key directly (handy inside JS-built strings, e.g. chart labels).
function t(key) {
    const entry = i18nDictionary[key];
    if (!entry) return key;
    return entry[getCurrentLanguage()] || entry.en;
}

// Apply the saved language as soon as the DOM is ready.
document.addEventListener("DOMContentLoaded", () => applyLanguage(getCurrentLanguage()));
