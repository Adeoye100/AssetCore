# Company Asset Management System
## Technical Proposal & Implementation Plan

**Author:** Opeyemi  
**Project Type:** Desktop Application Development  
**Technology Stack:** Qt 6.8 (C++), SQLite  
**Timeline:** 2 Weeks  
**Date:** May 2026  

---

## Executive Summary

### Problem Statement

Organizations across Africa and globally struggle with asset tracking inefficiencies. Traditional approaches using spreadsheets (Excel, Google Sheets) lead to:

- **Data integrity issues**: Multiple versions, manual entry errors, lost records
- **Collaboration bottlenecks**: File locking, version conflicts, email-based workflows
- **Reporting delays**: Manual aggregation, no real-time insights
- **Audit challenges**: No change tracking, limited accountability
- **Scalability constraints**: Performance degradation with large datasets

A medium-sized organization with 500+ assets (computers, furniture, equipment) loses an estimated **15-20 hours monthly** to manual asset reconciliation and reporting.

### Proposed Solution

A **cross-platform desktop application** built with Qt/C++ and SQLite that provides:

✓ Real-time asset registration and tracking  
✓ Centralized database with data integrity guarantees  
✓ Instant search, filter, and reporting capabilities  
✓ Offline-first operation (no internet dependency)  
✓ Export functionality for compliance and auditing  
✓ Intuitive UI for non-technical users  

### Business Value

| Metric | Current State | With Solution | Improvement |
|--------|---------------|---------------|-------------|
| Asset registration time | 5-10 min/asset | 1-2 min/asset | 70% reduction |
| Monthly reconciliation | 15-20 hours | 2-3 hours | 85% reduction |
| Data accuracy | ~85% (manual errors) | 99%+ | Significant |
| Report generation | 2-3 hours | < 5 minutes | 95% reduction |

### Technical Rationale

**Why Qt/C++?**
- Native performance (no runtime overhead of Electron/web-based solutions)
- Cross-platform deployment (Linux, Windows, macOS from single codebase)
- Professional UI toolkit used in industries (automotive, medical devices, aerospace)
- Long-term stability (Qt has 30+ years of proven production use)

**Why SQLite?**
- Zero-configuration embedded database (no server setup required)
- ACID compliance (data integrity guarantees)
- Used by billions of devices globally (Apple, Google, Mozilla)
- Single-file portability (easy backup, migration, sharing)

---

## Technical Architecture

### System Overview

```
┌─────────────────────────────────────────────────────────────┐
│                    PRESENTATION LAYER                       │
│                                                             │
│  ┌──────────────┐  ┌──────────────┐  ┌──────────────┐    │
│  │ Main Window  │  │ Asset Dialog │  │ Reports View │    │
│  │ (QMainWindow)│  │ (QDialog)    │  │ (QWidget)    │    │
│  └──────────────┘  └──────────────┘  └──────────────┘    │
│                                                             │
│  Qt Widgets Framework (Native UI Controls)                 │
└─────────────────────┬───────────────────────────────────────┘
                      │
                      ▼
┌─────────────────────────────────────────────────────────────┐
│                   BUSINESS LOGIC LAYER                      │
│                                                             │
│  ┌──────────────────┐  ┌──────────────────┐               │
│  │ AssetManager     │  │ CategoryManager  │               │
│  │ - createAsset()  │  │ - getCategories()│               │
│  │ - updateAsset()  │  │ - addCategory()  │               │
│  │ - deleteAsset()  │  │                  │               │
│  │ - searchAssets() │  │                  │               │
│  └──────────────────┘  └──────────────────┘               │
│                                                             │
│  C++ Classes (Validation, Business Rules)                  │
└─────────────────────┬───────────────────────────────────────┘
                      │
                      ▼
┌─────────────────────────────────────────────────────────────┐
│                    DATA ACCESS LAYER                        │
│                                                             │
│  ┌──────────────────────────────────────────┐              │
│  │         DatabaseManager                  │              │
│  │  - QSqlDatabase connection               │              │
│  │  - QSqlQuery execution                   │              │
│  │  - QSqlTableModel for views              │              │
│  └──────────────────────────────────────────┘              │
│                                                             │
│  Qt SQL Module (Database Abstraction)                      │
└─────────────────────┬───────────────────────────────────────┘
                      │
                      ▼
              ┌───────────────┐
              │   SQLite DB   │
              │  (assets.db)  │
              └───────────────┘
```

### Technology Stack

| Layer | Technology | Version | Purpose |
|-------|-----------|---------|---------|
| UI Framework | Qt Widgets | 6.8.3 | Native desktop UI |
| Programming Language | C++ | C++17 | Application logic |
| Database | SQLite | 3.x | Data persistence |
| Build System | CMake | 3.16+ | Cross-platform builds |
| IDE | Qt Creator | 19.0.1 | Development environment |

---

## Database Design

### Entity-Relationship Diagram

```
┌─────────────────────┐
│    CATEGORIES       │
├─────────────────────┤
│ id (PK)             │
│ name                │
│ description         │
└──────────┬──────────┘
           │
           │ 1:N
           │
           ▼
┌─────────────────────┐
│      ASSETS         │
├─────────────────────┤
│ id (PK)             │
│ name                │
│ category_id (FK)    │
│ serial_number       │
│ purchase_date       │
│ purchase_cost       │
│ location            │
│ assigned_to         │
│ status              │
│ notes               │
│ created_at          │
└─────────────────────┘
```

### Database Schema

```sql
-- Categories table: Asset classification
CREATE TABLE categories (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    name TEXT NOT NULL UNIQUE,
    description TEXT,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

-- Assets table: Core asset records
CREATE TABLE assets (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    name TEXT NOT NULL,
    category_id INTEGER NOT NULL,
    serial_number TEXT UNIQUE,
    purchase_date DATE,
    purchase_cost REAL CHECK(purchase_cost >= 0),
    location TEXT,
    assigned_to TEXT,
    status TEXT CHECK(status IN ('Available', 'In Use', 'Maintenance', 'Retired')) DEFAULT 'Available',
    notes TEXT,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (category_id) REFERENCES categories(id) ON DELETE RESTRICT
);

-- Indexes for performance
CREATE INDEX idx_assets_category ON assets(category_id);
CREATE INDEX idx_assets_status ON assets(status);
CREATE INDEX idx_assets_serial ON assets(serial_number);
CREATE INDEX idx_assets_location ON assets(location);

-- Trigger to update timestamp on modification
CREATE TRIGGER update_asset_timestamp 
AFTER UPDATE ON assets
BEGIN
    UPDATE assets SET updated_at = CURRENT_TIMESTAMP WHERE id = NEW.id;
END;

-- Sample categories (initial data)
INSERT INTO categories (name, description) VALUES 
    ('Computer Hardware', 'Laptops, desktops, servers, workstations'),
    ('Peripherals', 'Monitors, keyboards, mice, printers, scanners'),
    ('Furniture', 'Desks, chairs, filing cabinets, shelving'),
    ('Office Equipment', 'Projectors, whiteboards, phones, cameras'),
    ('Software Licenses', 'Operating systems, productivity suites, development tools'),
    ('Networking', 'Routers, switches, access points, cables');
```

### Data Validation Rules

| Field | Validation | Rationale |
|-------|-----------|-----------|
| `name` | Required, max 200 chars | Prevent empty or excessively long names |
| `serial_number` | Unique, alphanumeric | Ensure asset uniqueness |
| `purchase_cost` | >= 0, numeric | Prevent negative costs |
| `status` | Enum constraint | Enforce valid states |
| `category_id` | Foreign key + NOT NULL | Ensure referential integrity |

---

## Feature Specifications

### Core Features (MVP - Week 2 Implementation)

#### 1. Asset Management (CRUD Operations)

**Create Asset**
- **UI**: Modal dialog with form fields
- **Fields**: Name, Category (dropdown), Serial Number, Purchase Date (date picker), Cost, Location, Assigned To, Status, Notes
- **Validation**: Required fields, unique serial number, positive cost
- **Output**: New record in database, refresh main table view

**Read/List Assets**
- **UI**: Main window with QTableView
- **Display**: Sortable columns (click header to sort)
- **Pagination**: Display all (SQLite handles 10k+ records efficiently)
- **Columns**: ID, Name, Category, Serial Number, Status, Location, Assigned To, Purchase Date

**Update Asset**
- **Trigger**: Double-click row or "Edit" button
- **UI**: Pre-populated form dialog (same as Create)
- **Validation**: Same as Create, plus confirm before saving
- **Output**: Updated record, refresh view

**Delete Asset**
- **Trigger**: Select row + "Delete" button or Del key
- **UI**: Confirmation dialog ("Are you sure you want to delete [Asset Name]?")
- **Validation**: Cannot delete if referenced elsewhere (future-proofing)
- **Output**: Remove from database, refresh view

#### 2. Search & Filter

**Search Bar**
- **Location**: Top of main window
- **Behavior**: Real-time filtering as user types
- **Scope**: Search across name, serial number, location, assigned_to fields
- **Implementation**: SQL `WHERE LIKE '%query%'` on multiple columns

**Category Filter**
- **UI**: Dropdown above table ("All Categories" + dynamic list)
- **Behavior**: Filter table to show only selected category
- **Implementation**: SQL `WHERE category_id = ?`

**Status Filter**
- **UI**: Dropdown ("All Statuses", "Available", "In Use", "Maintenance", "Retired")
- **Behavior**: Filter by asset status
- **Combination**: Filters stack (Category AND Status AND Search)

#### 3. Category Management

**Add Category**
- **UI**: Simple dialog (Name, Description fields)
- **Validation**: Unique name, required
- **Access**: Settings menu or toolbar button

**Edit/Delete Category**
- **UI**: Category list dialog with Edit/Delete buttons
- **Constraint**: Cannot delete category with existing assets (FK constraint)
- **Use Case**: Organization structure changes

#### 4. Reporting

**Available Reports:**

1. **Asset Summary**
   - Total assets count
   - Total asset value (SUM of purchase_cost)
   - Assets by status (Available: X, In Use: Y, etc.)
   - Assets by category (breakdown)

2. **Category Breakdown**
   - Table: Category | Count | Total Value
   - Sorted by count descending

3. **Location Inventory**
   - Table: Location | Asset Count
   - Useful for office audits

4. **Export to CSV**
   - Export current view (with active filters) to CSV
   - Use case: Import into Excel for external reporting
   - Implementation: QTextStream writing comma-separated values

**Report UI:**
- Dedicated "Reports" menu or tab
- Display in QTextBrowser (read-only HTML formatted text)
- "Export" button to save report as PDF/CSV

---

## User Interface Design

### Main Window Layout

```
┌────────────────────────────────────────────────────────────────┐
│ File   Edit   View   Reports   Help                           │
├────────────────────────────────────────────────────────────────┤
│ [+ Add Asset] [Edit] [Delete] [Refresh]      [Search: _____] │
│                                                                 │
│ Category: [All Categories ▼]  Status: [All Statuses ▼]        │
├────────────────────────────────────────────────────────────────┤
│ ID │ Name           │ Category  │ Serial    │ Status │ Location│
│────┼────────────────┼───────────┼───────────┼────────┼─────────│
│ 1  │ Dell Laptop    │ Computer  │ DL2024001 │ In Use │ Office A│
│ 2  │ HP Monitor     │ Peripheral│ HPM9876   │ Avail. │ Office A│
│ 3  │ Office Chair   │ Furniture │ OC5432    │ In Use │ Office B│
│ ...│                │           │           │        │         │
├────────────────────────────────────────────────────────────────┤
│ Total Assets: 243 │ Total Value: $125,430.00 │ Selected: 1    │
└────────────────────────────────────────────────────────────────┘
```

### Add/Edit Asset Dialog

```
┌──────────────────────────────────────┐
│        Add New Asset                 │
├──────────────────────────────────────┤
│                                      │
│  Asset Name: *                       │
│  [_____________________________]     │
│                                      │
│  Category: *                         │
│  [Computer Hardware        ▼]        │
│                                      │
│  Serial Number:                      │
│  [_____________________________]     │
│                                      │
│  Purchase Date:                      │
│  [05/07/2026               📅]       │
│                                      │
│  Purchase Cost:                      │
│  [$_____________________________]    │
│                                      │
│  Location:                           │
│  [_____________________________]     │
│                                      │
│  Assigned To:                        │
│  [_____________________________]     │
│                                      │
│  Status: *                           │
│  [Available                ▼]        │
│                                      │
│  Notes:                              │
│  [___________________________        │
│   ___________________________        │
│   ___________________________]       │
│                                      │
│         [Cancel]  [Save]             │
└──────────────────────────────────────┘
```

### Reports View

```
┌──────────────────────────────────────┐
│         Asset Reports                │
├──────────────────────────────────────┤
│ [Summary] [Category] [Location]      │
├──────────────────────────────────────┤
│                                      │
│  ASSET SUMMARY REPORT                │
│  Generated: May 7, 2026 14:30        │
│  ────────────────────────────        │
│                                      │
│  Total Assets: 243                   │
│  Total Value: $125,430.00            │
│                                      │
│  BY STATUS:                          │
│  ├─ Available: 89 (37%)              │
│  ├─ In Use: 142 (58%)                │
│  ├─ Maintenance: 8 (3%)              │
│  └─ Retired: 4 (2%)                  │
│                                      │
│  BY CATEGORY:                        │
│  ├─ Computer Hardware: 98 ($78,500)  │
│  ├─ Peripherals: 76 ($12,300)        │
│  ├─ Furniture: 54 ($28,400)          │
│  └─ Office Equipment: 15 ($6,230)    │
│                                      │
│          [Export to PDF] [Export CSV]│
└──────────────────────────────────────┘
```

---

## Implementation Timeline

### Week 1: Proposal, Design & Foundation (Days 1-7)

| Day | Tasks | Deliverables | Hours |
|-----|-------|--------------|-------|
| **1-2** | **Qt Framework Learning** | | **12-16** |
| | - Install Qt 6.8.3 with Desktop gcc_64 | Qt Creator operational | |
| | - Complete official Qt Widgets tutorial | 3 sample apps (Hello World, Form, Table) | |
| | - Study QSqlDatabase, QSqlQuery, QSqlTableModel docs | Code snippets tested | |
| **3-4** | **Proposal Writing** | | **10-12** |
| | - Draft problem statement and solution | This document sections 1-3 | |
| | - Create database schema and ER diagrams | SQL schema finalized | |
| | - Design UI mockups in Qt Designer | .ui files for main window and dialogs | |
| | - Review and refine proposal | Final proposal ready for submission | |
| **5-7** | **Database & Architecture Setup** | | **12-15** |
| | - Implement DatabaseManager class | C++ wrapper for SQLite operations | |
| | - Create tables, indexes, triggers | assets.db with schema | |
| | - Insert sample data (50-100 test assets) | Populated database for testing | |
| | - Write unit tests for database operations | Verification of CRUD functions | |
| | - Set up project structure in Qt Creator | CMakeLists.txt, header/source organization | |

**Week 1 Deliverable:** Complete proposal document + functional database layer + UI mockups

---

### Week 2: Implementation & Testing (Days 8-14)

| Day | Tasks | Deliverables | Hours |
|-----|-------|--------------|-------|
| **8-9** | **Core UI & Asset CRUD** | | **14-16** |
| | - Implement MainWindow with QTableView | Main window displays assets | |
| | - Create AssetDialog for Add/Edit | Functional form with validation | |
| | - Connect UI to database (QSqlTableModel) | Real-time data binding | |
| | - Implement Add Asset functionality | Create operation working | |
| | - Implement Edit Asset functionality | Update operation working | |
| | - Implement Delete Asset with confirmation | Delete operation working | |
| **10-11** | **Search, Filter & Categories** | | **12-14** |
| | - Implement search bar with live filtering | Search across multiple fields | |
| | - Add category filter dropdown | Filter by category | |
| | - Add status filter dropdown | Filter by status | |
| | - Implement category management dialog | Add/edit/delete categories | |
| | - Test filter combinations | All filters working together | |
| **12-13** | **Reports & Data Export** | | **10-12** |
| | - Create ReportDialog UI | Reports window layout | |
| | - Implement Asset Summary report | SQL aggregation queries | |
| | - Implement Category Breakdown report | Group by category with sums | |
| | - Implement Location Inventory report | Group by location | |
| | - Add CSV export functionality | Export filtered data to CSV | |
| | - Error handling and edge cases | Graceful error messages | |
| **14** | **Testing, Documentation & Polish** | | **8-10** |
| | - Comprehensive testing (add 200+ assets) | Performance verification | |
| | - UI polish (icons, tooltips, keyboard shortcuts) | Professional look and feel | |
| | - Write user manual (screenshots + instructions) | README.md with usage guide | |
| | - Code documentation (comments, Doxygen) | Well-documented codebase | |
| | - Prepare demo presentation | Ready for submission/demo | |

**Week 2 Deliverable:** Fully functional Asset Management System with documentation

---

## Risk Assessment & Mitigation

### Technical Risks

| Risk | Probability | Impact | Mitigation Strategy |
|------|------------|--------|---------------------|
| **Qt learning curve too steep** | Medium | High | - Focus only on Qt Widgets (skip QML)<br>- Use Qt Designer for UI<br>- Follow official tutorials verbatim |
| **Database design flaws discovered late** | Low | Medium | - Finalize schema in Week 1<br>- Add sample data early to test<br>- Use foreign keys and constraints from start |
| **Scope creep (feature additions)** | High | High | - Strict feature freeze after Day 7<br>- Document "Future Enhancements" separately<br>- Time-box each implementation phase |
| **Build/compilation issues** | Medium | Medium | - Test build environment Day 1<br>- Use CMake (Qt's standard)<br>- Version control (Git) for rollback capability |
| **Performance issues with large datasets** | Low | Low | - SQLite handles 100k+ rows easily<br>- Add indexes on search columns<br>- Test with 500-1000 asset records |

### Schedule Risks

| Risk | Probability | Impact | Mitigation Strategy |
|------|------------|--------|---------------------|
| **Week 1 proposal takes longer than planned** | Medium | Medium | - Proposal template provided (this document)<br>- Allocate 4 days (buffer included) |
| **Blocked by Qt installation issues** | Low | High | - Use online installer with resume capability<br>- Install system dependencies first<br>- Backup plan: Use VirtualBox with pre-configured Qt |
| **Testing reveals major bugs late (Day 13-14)** | Medium | High | - Incremental testing throughout Week 2<br>- Manual testing after each feature<br>- Focus on core features; defer nice-to-haves |

---

## Testing Strategy

### Unit Testing (C++ Business Logic)

```cpp
// Example: Test asset validation
void TestAssetManager::testAssetCreation() {
    AssetManager manager;
    Asset asset;
    asset.name = "Test Laptop";
    asset.categoryId = 1;
    asset.serialNumber = "TEST001";
    asset.purchaseCost = 1500.00;
    
    QVERIFY(manager.createAsset(asset) == true);
    QVERIFY(asset.id > 0); // Auto-generated ID
}

void TestAssetManager::testInvalidCost() {
    AssetManager manager;
    Asset asset;
    asset.name = "Invalid Asset";
    asset.purchaseCost = -100.00; // Negative cost
    
    QVERIFY(manager.createAsset(asset) == false); // Should fail validation
}
```

### Integration Testing (Database Operations)

- **Create-Read-Update-Delete cycle**: Insert asset, retrieve it, update fields, delete, verify deletion
- **Foreign key constraints**: Attempt to delete category with existing assets (should fail)
- **Unique constraints**: Attempt to insert duplicate serial number (should fail)
- **Transaction rollback**: Test database consistency on failure

### Manual UI Testing (Week 2, Day 14)

| Test Case | Steps | Expected Result |
|-----------|-------|-----------------|
| **Add Asset** | 1. Click "Add Asset"<br>2. Fill form<br>3. Click "Save" | New row appears in table, database updated |
| **Edit Asset** | 1. Double-click row<br>2. Modify fields<br>3. Save | Row updates in table, changes persisted |
| **Delete Asset** | 1. Select row<br>2. Press Delete<br>3. Confirm | Row removed, database updated |
| **Search** | 1. Type in search bar<br>2. Observe filtering | Only matching assets displayed |
| **Filter Combination** | 1. Select category<br>2. Select status<br>3. Search | Filters stack correctly (AND logic) |
| **Generate Report** | 1. Open Reports<br>2. Click "Summary" | Correct counts and sums displayed |
| **Export CSV** | 1. Apply filters<br>2. Export to CSV | CSV contains only filtered data |

### Performance Testing

- **Load test**: Import 1,000 asset records, verify UI responsiveness
- **Search performance**: Search across 1,000 records (should be instant)
- **Report generation**: Generate summary on 1,000 assets (< 1 second)

**Acceptance Criteria:** All operations complete in < 2 seconds on a mid-range laptop (Intel i5, 8GB RAM)

---

## Deployment & Maintenance

### Deployment Plan

**Platform Support:**
- **Primary**: Linux (Kubuntu 24.04 - development machine)
- **Secondary**: Windows 10/11, macOS (future cross-compilation)

**Installation Package:**
```bash
# Linux AppImage (single executable file)
AssetManager-1.0.0-x86_64.AppImage

# Windows (future)
AssetManagerSetup.exe  # Qt Installer Framework

# macOS (future)
AssetManager.dmg  # Disk image with .app bundle
```

**Distribution:**
- GitHub Releases with binary downloads
- Internal company network share (for organization deployment)

### User Training

**Documentation:**
1. **README.md**: Quick start guide, installation instructions
2. **User Manual**: Step-by-step screenshots for each feature
3. **Video Demo**: 5-minute walkthrough (screen recording)

**Training Session:**
- 30-minute live demo for end users
- Focus on daily workflows (add, search, generate report)
- Q&A session

### Maintenance Plan

**Version Control:**
- Git repository with semantic versioning (v1.0.0, v1.1.0, etc.)
- Branching strategy: `main` (stable), `develop` (next release)

**Bug Fixes:**
- User-reported bugs tracked in GitHub Issues
- Critical bugs (data loss, crashes): Fixed within 2 days
- Minor bugs (UI glitches): Batched for monthly releases

**Feature Enhancements (Post-MVP):**
- User authentication (login system)
- Asset history tracking (audit log of all changes)
- Barcode scanning (integrate with USB scanners)
- Cloud backup integration (sync to Dropbox/Google Drive)
- Mobile app (Qt for Android/iOS)

---

## Future Enhancements (Version 2.0+)

### Advanced Features (Not in 2-Week Scope)

1. **Multi-User Support**
   - User authentication and roles (Admin, Manager, Viewer)
   - Permissions-based access control
   - Audit log (who changed what, when)

2. **Asset Lifecycle Management**
   - Depreciation tracking (calculate current value)
   - Maintenance scheduling (alert for service due dates)
   - Warranty tracking (expiration alerts)

3. **Advanced Reporting**
   - Charts and graphs (Qt Charts module)
   - Custom report builder (user-defined queries)
   - Scheduled reports (email PDF summary weekly)

4. **Integration & Import/Export**
   - Import from Excel/CSV (bulk asset upload)
   - Export to PDF (formatted reports)
   - REST API (integrate with other systems)
   - Barcode label printing

5. **Cloud Features**
   - Centralized database server (PostgreSQL)
   - Multi-device sync
   - Web-based dashboard (Qt WebAssembly)

6. **Mobile Companion App**
   - Qt for Android/iOS
   - Asset scanning with camera
   - Quick asset lookup

---

## Cost-Benefit Analysis

### Development Costs

| Item | Cost | Notes |
|------|------|-------|
| Qt License | $0 | Open-source LGPL license (free for this use case) |
| Development Time | 80 hours | 2 weeks @ 40 hours/week (learning + implementation) |
| Hardware | $0 | Using existing Dell Latitude E5570 |
| **Total** | **$0 (+ time investment)** | |

### Operational Costs (Annual)

| Item | Cost | Notes |
|------|------|-------|
| Hosting | $0 | Desktop app, no server required |
| Licensing | $0 | SQLite is public domain |
| Maintenance | Minimal | Self-maintained, no third-party dependencies |
| **Total** | **~$0/year** | |

### ROI Calculation (For a 50-Person Organization)

**Current State (Spreadsheet-Based):**
- 15 hours/month @ $25/hour = $375/month = **$4,500/year** in staff time

**With Asset Management System:**
- 3 hours/month @ $25/hour = $75/month = **$900/year** in staff time

**Annual Savings: $3,600**  
**Payback Period: Immediate** (zero cost solution)

**Intangible Benefits:**
- Reduced audit stress (compliance readiness)
- Improved asset accountability (theft/loss reduction)
- Better budgeting (accurate asset valuation)
- Professional image (vs. Excel spreadsheets)

---

## Biblical & Philosophical Foundation

*"The plans of the diligent lead to profit as surely as haste leads to poverty."* (Proverbs 21:5)

This project embodies disciplined execution:
- **Clear scope** (no feature creep)
- **Realistic timeline** (2 weeks, not 2 months of half-effort)
- **Production mindset** (real-world business problem, not toy project)

*"Whatever you do, work at it with all your heart, as working for the Lord, not for human masters."* (Colossians 3:23)

Software craftsmanship is not about tools—it's about solving real problems with excellence. This Asset Management System serves:
- **Organizations** reducing inefficiency
- **Accountants** gaining visibility
- **IT staff** tracking equipment
- **Opeyemi** building depth in systems engineering

As the master craftsman Bezalel was *"filled with the Spirit of God, with wisdom, understanding, knowledge and all kinds of skills"* (Exodus 31:3), this project develops:
- **Wisdom** (choosing the right stack for the problem)
- **Understanding** (database design, UI/UX principles)
- **Knowledge** (Qt framework, C++ mastery, SQLite)
- **Skill** (translating requirements into working software)

---

## Conclusion

This Company Asset Management System represents a strategic pivot from web technologies (React/Node/TypeScript in Soma) to **native systems development** (Qt/C++/SQLite). It demonstrates:

✓ **Systems thinking**: Database design, data integrity, performance  
✓ **Software engineering discipline**: Architecture, testing, documentation  
✓ **Production readiness**: Real business value, deployment plan, maintenance strategy  
✓ **Cross-platform capability**: Write once, deploy everywhere (Linux/Windows/macOS)  

### Success Criteria

**Technical:**
- [ ] All CRUD operations functional and tested
- [ ] Search and filtering work correctly
- [ ] Reports generate accurate data
- [ ] Application runs without crashes on 1,000+ asset records
- [ ] Code is well-documented and maintainable

**Business:**
- [ ] Reduces asset management time by 70%+
- [ ] Improves data accuracy to 99%+
- [ ] Usable by non-technical staff with minimal training
- [ ] Deployable on Windows/Linux without server setup

**Personal Growth:**
- [ ] Qt Widgets mastery (foundation for future Qt projects)
- [ ] C++ production code experience (beyond tutorials)
- [ ] Database design competency (schema, constraints, optimization)
- [ ] Portfolio-worthy project (demonstrable to employers)

### Next Steps

1. **Approve this proposal** (academic/professional submission if required)
2. **Install Qt development environment** (already in progress)
3. **Begin Week 1 execution** (learning, design, database setup)
4. **Daily progress tracking** (commit code daily, update task checklist)
5. **Week 2: Build sprint** (implementation marathon)
6. **Day 14: Demo and documentation** (project completion)

---

## Appendices

### Appendix A: Code Sample (Asset Class Definition)

```cpp
// asset.h - Data model for an asset
#ifndef ASSET_H
#define ASSET_H

#include <QString>
#include <QDate>

class Asset {
public:
    int id;                     // Primary key (auto-increment)
    QString name;               // Asset name
    int categoryId;             // Foreign key to categories
    QString serialNumber;       // Unique identifier
    QDate purchaseDate;         // Date of purchase
    double purchaseCost;        // Purchase cost
    QString location;           // Physical location
    QString assignedTo;         // Person responsible
    QString status;             // Available, In Use, Maintenance, Retired
    QString notes;              // Additional information
    
    // Validation
    bool isValid() const {
        return !name.isEmpty() && 
               categoryId > 0 && 
               purchaseCost >= 0;
    }
};

#endif // ASSET_H
```

### Appendix B: Sample SQL Queries

```sql
-- Search assets by keyword across multiple fields
SELECT a.*, c.name as category_name 
FROM assets a
JOIN categories c ON a.category_id = c.id
WHERE a.name LIKE '%laptop%' 
   OR a.serial_number LIKE '%laptop%'
   OR a.location LIKE '%laptop%'
   OR a.assigned_to LIKE '%laptop%';

-- Generate category breakdown report
SELECT c.name AS category, 
       COUNT(a.id) AS asset_count,
       SUM(a.purchase_cost) AS total_value
FROM categories c
LEFT JOIN assets a ON c.id = a.category_id
GROUP BY c.id, c.name
ORDER BY asset_count DESC;

-- Find assets needing maintenance (example extension)
SELECT * FROM assets 
WHERE status = 'Maintenance'
ORDER BY updated_at DESC;
```

### Appendix C: References

**Technical Documentation:**
1. Qt Documentation: https://doc.qt.io/qt-6/
2. SQLite Documentation: https://www.sqlite.org/docs.html
3. C++ Reference: https://en.cppreference.com/

**Learning Resources:**
1. "C++ GUI Programming with Qt 4" by Jasmin Blanchette (Qt Press)
2. Qt Widgets Tutorial: https://doc.qt.io/qt-6/qtwidgets-index.html
3. SQLite Tutorial: https://www.sqlitetutorial.net/

**Project Management:**
1. Git Version Control: https://git-scm.com/doc
2. CMake Documentation: https://cmake.org/documentation/

---

**Prepared by:** Opeyemi  
**Contact:** [Your Email/LinkedIn]  
**Date:** May 7, 2026  
**Version:** 1.0 - Final Proposal

---

*"Commit your work to the LORD, and your plans will be established."* (Proverbs 16:3)
