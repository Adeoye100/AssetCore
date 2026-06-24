#include <utility>
#include <QSqlQuery>
#include <QSqlDatabase>
#include <QSqlError>
#include "assetformdialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QDialogButtonBox>
#include <QMessageBox>
#include <QDateEdit>
#include <QDoubleSpinBox>
#include <QComboBox>
#include <QLineEdit>
#include <QTextEdit>
#include <QLabel>
#include <QPushButton>
#include <QScrollArea>
#include <QScrollBar>
#include <QStyle>

// ── Constructors ─────────────────────────────────────────────────────────────

AssetFormDialog::AssetFormDialog(QWidget* parent)
    : QDialog(parent), m_editAssetId(-1)
{
    setWindowTitle("Add New Asset");
    setMinimumWidth(660);
    setMinimumHeight(600);
    setupUi();
    populateCombos();
    // Auto-generate the next available asset tag — prevents UNIQUE collisions
    {
        QSqlQuery q(QSqlDatabase::database());
        q.prepare(
            "SELECT 'AST-' || printf('%03d', "
            "  COALESCE(MAX(CAST(SUBSTR(asset_tag, 5) AS INTEGER)), 0) + 1) "
            "FROM assets"
        );
        if (q.exec() && q.next())
            m_assetTag->setText(q.value(0).toString());
    }
}

AssetFormDialog::AssetFormDialog(int assetId, QWidget* parent)
    : QDialog(parent), m_editAssetId(assetId)
{
    setWindowTitle("Edit Asset");
    setMinimumWidth(660);
    setMinimumHeight(600);
    setupUi();
    populateCombos();
    loadAsset(assetId);
}

// ── UI setup ─────────────────────────────────────────────────────────────────

void AssetFormDialog::setupUi()
{
    // Apply local styling: Dark theme + Scrollbars + MongoDB-style Hover snappiness
    this->setStyleSheet(R"(
        QDialog { background-color: #1A1C1A; }

        /* Scroll Area & Scrollbar Styling */
        QScrollArea { border: none; background-color: transparent; }
        QWidget#scrollContent { background-color: #1A1C1A; }

        QScrollBar:vertical {
            border: none;
            background: #1A1C1A;
            width: 10px;
            margin: 0px;
        }
        QScrollBar::handle:vertical {
            background: #4A554E;
            min-height: 30px;
            border-radius: 5px;
        }
        QScrollBar::handle:vertical:hover { background: #73B877; }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { border: none; background: none; }

        /* Group Boxes & Typography (Fixed Text Clipping) */
        QGroupBox {
            background-color: #222623;
            border: 1px solid #2E3631;
            border-radius: 8px;
            margin-top: 28px;    /* Space ABOVE the box for the title */
            padding-top: 12px;   /* Space INSIDE the box so fields don't hit the border */
            font-size: 14px;
            font-weight: bold;
            color: #FFFFFF;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            subcontrol-position: top left;
            padding: 0 6px;
            left: 12px; /* Indent the title slightly */
            /* Removed the negative top property that was slicing the text */
        }
        QLabel {
            color: #8A958E;
            font-size: 11px;
            font-weight: bold;
        }

        /* Inputs */
        QLineEdit, QComboBox, QDateEdit, QDoubleSpinBox, QTextEdit {
            background-color: #161816;
            border: 1px solid #2E3631;
            border-radius: 4px;
            padding: 8px;
            color: #E0E0E0;
            selection-background-color: #73B877;
        }
        QLineEdit:focus, QComboBox:focus, QDateEdit:focus, QDoubleSpinBox:focus, QTextEdit:focus {
            border: 1px solid #73B877;
        }

        /* ── MongoDB Style Interactive Buttons ── */
        QWidget#bottomBar {
            background-color: #1A1C1A;
            border-top: 1px #2E3631;
        }

        QPushButton#saveBtn {
            background-color: #73B877;
            color: #000000;
            border-radius: 4px;
            padding: 10px 24px;
            border: 2px transparent;
        }
        QPushButton#saveBtn:hover {
            background-color: #1A1C1A;
            color: #73B877;
            border: 2px solid #73B877;
            border-radius: 20px; /* Instant shape morph */
        }

        QPushButton#cancelBtn {
            background-color: transparent;
            color: #8A958E;
            font-weight: bold;
            padding: 10px 24px;
            border: 2px solid transparent;
            border-radius: 4px;
        }
        QPushButton#cancelBtn:hover {
            color: #FFFFFF;
            background-color: #2E3631;
            border-radius: 20px; /* Instant shape morph */
        }
    )");

    // ── Root Layout ──
    auto* rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

    // ── Scroll Area Setup ──
    QScrollArea* scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);

    QWidget* scrollContent = new QWidget();
    scrollContent->setObjectName("scrollContent");
    auto* contentLayout = new QVBoxLayout(scrollContent);
    contentLayout->setSpacing(20);
    contentLayout->setContentsMargins(32, 24, 32, 24);

    // ── Section 1: Basic Information ──
    QGroupBox* basicGrp = new QGroupBox("Basic Information");
    QGridLayout* basicGrid = new QGridLayout(basicGrp);
    basicGrid->setSpacing(16);
    basicGrid->setContentsMargins(20, 16, 20, 20);

    m_name         = makeInput("e.g. MacBook Pro 16\"");
    m_category     = new QComboBox(this);
    m_assetTag     = makeInput("e.g. AST-001");
    m_serialNumber = makeInput("Enter S/N");
    m_status       = new QComboBox(this);
    m_status->addItems({"active", "assigned", "maintenance", "retired"});

    basicGrid->addWidget(makeLabel("ASSET NAME *"), 0, 0);
    basicGrid->addWidget(m_name, 1, 0);
    basicGrid->addWidget(makeLabel("CATEGORY *"), 0, 1);
    basicGrid->addWidget(m_category, 1, 1);

    basicGrid->addWidget(makeLabel("ASSET TAG *"), 2, 0);
    basicGrid->addWidget(m_assetTag, 3, 0);
    basicGrid->addWidget(makeLabel("SERIAL NUMBER"), 2, 1);
    basicGrid->addWidget(m_serialNumber, 3, 1);

    basicGrid->addWidget(makeLabel("STATUS"), 4, 0);
    basicGrid->addWidget(m_status, 5, 0);

    // ── Section 2: Purchase Details ──
    QGroupBox* purchaseGrp = new QGroupBox("Purchase Details");
    QGridLayout* purchaseGrid = new QGridLayout(purchaseGrp);
    purchaseGrid->setSpacing(16);
    purchaseGrid->setContentsMargins(20, 16, 20, 20);

    m_purchaseDate = new QDateEdit(QDate::currentDate(), this);
    m_purchaseDate->setCalendarPopup(true);
    m_purchasePrice = new QDoubleSpinBox(this);
    m_purchasePrice->setRange(0, 10000000);
    m_purchasePrice->setPrefix("$ ");
    m_purchasePrice->setButtonSymbols(QAbstractSpinBox::NoButtons);

    m_vendor = makeInput("e.g. Apple Enterprise");
    m_warrantyExpiry = new QDateEdit(QDate::currentDate().addYears(1), this);
    m_warrantyExpiry->setCalendarPopup(true);

    purchaseGrid->addWidget(makeLabel("PURCHASE DATE"), 0, 0);
    purchaseGrid->addWidget(m_purchaseDate, 1, 0);
    purchaseGrid->addWidget(makeLabel("PURCHASE PRICE ($)"), 0, 1);
    purchaseGrid->addWidget(m_purchasePrice, 1, 1);

    purchaseGrid->addWidget(makeLabel("VENDOR"), 2, 0);
    purchaseGrid->addWidget(m_vendor, 3, 0);
    purchaseGrid->addWidget(makeLabel("WARRANTY EXPIRY / PO"), 2, 1);
    purchaseGrid->addWidget(m_warrantyExpiry, 3, 1);

    // ── Section 3: Initial Assignment ──
    QGroupBox* assignGrp = new QGroupBox("Initial Assignment");
    QGridLayout* assignGrid = new QGridLayout(assignGrp);
    assignGrid->setSpacing(16);
    assignGrid->setContentsMargins(20, 16, 20, 20);

    m_assignedTo = new QComboBox(this);
    m_location   = makeInput("Select location");
    m_notes      = new QTextEdit(this);
    m_notes->setMaximumHeight(60);
    m_notes->setPlaceholderText("Optional notes or department details...");

    assignGrid->addWidget(makeLabel("ASSIGN TO EMPLOYEE"), 0, 0, 1, 2);
    assignGrid->addWidget(m_assignedTo, 1, 0, 1, 2);

    assignGrid->addWidget(makeLabel("LOCATION"), 2, 0);
    assignGrid->addWidget(m_location, 3, 0);
    assignGrid->addWidget(makeLabel("NOTES / DEPARTMENT"), 2, 1);
    assignGrid->addWidget(m_notes, 3, 1);

    // Add all groups to the scrolling container
    contentLayout->addWidget(basicGrp);
    contentLayout->addWidget(purchaseGrp);
    contentLayout->addWidget(assignGrp);
    contentLayout->addStretch(); // Pushes everything to the top

    // Finalize Scroll Area
    scrollArea->setWidget(scrollContent);
    rootLayout->addWidget(scrollArea, 1); // Expanding priority

    // ── Fixed Bottom Action Bar ──
    QWidget* bottomBar = new QWidget(this);
    bottomBar->setObjectName("bottomBar");
    auto* btnLayout = new QHBoxLayout(bottomBar);
    btnLayout->setContentsMargins(32, 16, 32, 16);

    m_cancelBtn = new QPushButton("CANCEL");
    m_cancelBtn->setObjectName("cancelBtn");
    m_cancelBtn->setCursor(Qt::PointingHandCursor);

    m_saveBtn = new QPushButton("✓ SAVE ASSET");
    m_saveBtn->setObjectName("saveBtn");
    m_saveBtn->setCursor(Qt::PointingHandCursor);

    btnLayout->addStretch();
    btnLayout->addWidget(m_cancelBtn);
    btnLayout->addWidget(m_saveBtn);

    rootLayout->addWidget(bottomBar, 0); // Fixed at minimum size

    // Connections
    connect(m_saveBtn,   &QPushButton::clicked, this, &AssetFormDialog::onSave);
    connect(m_cancelBtn, &QPushButton::clicked, this, &AssetFormDialog::onCancel);
}

// ── Data population ───────────────────────────────────────────────────────────

void AssetFormDialog::populateCombos()
{
    QList<Category> cats = m_categoryService.getAll();
    m_category->addItem("-- Select Category --", 0);
    for (const auto& c : std::as_const(cats))
        m_category->addItem(c.name, c.id);

    QList<Employee> emps = m_employeeService.getActiveForCombo();
    m_assignedTo->addItem("-- Unassigned --", 0);
    for (const auto& e : std::as_const(emps))
        m_assignedTo->addItem(e.full_name, e.id);
}

void AssetFormDialog::loadAsset(int id)
{
    auto opt = m_assetService.getById(id);
    if (!opt) return;
    const Asset& a = *opt;

    m_assetTag->setText(a.asset_tag);
    m_name->setText(a.name);
    m_serialNumber->setText(a.asset_tag);
    m_vendor->setText(a.vendor);
    m_location->setText(a.location);
    m_notes->setPlainText(a.notes);
    m_purchasePrice->setValue(a.purchase_price);

    int catIdx = m_category->findData(a.category_id);
    if (catIdx >= 0) m_category->setCurrentIndex(catIdx);

    if (!a.purchase_date.isEmpty())
        m_purchaseDate->setDate(QDate::fromString(a.purchase_date, "yyyy-MM-dd"));
    if (!a.warranty_expiry.isEmpty())
        m_warrantyExpiry->setDate(QDate::fromString(a.warranty_expiry, "yyyy-MM-dd"));

    int empIdx = m_assignedTo->findData(a.assigned_employee_id);
    if (empIdx >= 0) m_assignedTo->setCurrentIndex(empIdx);

    int stIdx = m_status->findText(statusToString(a.status));
    if (stIdx >= 0) m_status->setCurrentIndex(stIdx);
}

// ── Validation ────────────────────────────────────────────────────────────────

bool AssetFormDialog::validateForm()
{
    bool ok = true;
    if (m_assetTag->text().trimmed().isEmpty()) {
        setFieldError(m_assetTag, true);  ok = false;
    } else {
        setFieldError(m_assetTag, false);
    }
    if (m_name->text().trimmed().isEmpty()) {
        setFieldError(m_name, true);      ok = false;
    } else {
        setFieldError(m_name, false);
    }
    if (m_category->currentData().toInt() <= 0) {
        setFieldError(m_category, true);
        ok = false;
    } else {
        setFieldError(m_category, false);
    }
    if (!ok) {
        QMessageBox::warning(this, "Missing Information",
            "Please fill in all required fields marked with *.\n\n"
            "A valid Category must be selected -- "
            "\"-- Select Category --\" is a placeholder, not a real choice.");
    }
    return ok;
}

void AssetFormDialog::setFieldError(QWidget* field, bool hasError)
{
    if (hasError) {
        field->setStyleSheet("border: 1px solid #D9534F;");
    } else {
        field->setStyleSheet("");
    }
}

// ── Data collection ───────────────────────────────────────────────────────────

Asset AssetFormDialog::collectFormData() const
{
    Asset a;
    a.id                   = m_editAssetId;
    a.asset_tag            = m_assetTag->text().trimmed();
    a.name                 = m_name->text().trimmed();
    a.vendor               = m_vendor->text().trimmed();
    a.location             = m_location->text().trimmed();
    a.notes                = m_notes->toPlainText().trimmed();
    a.category_id          = m_category->currentData().toInt();
    a.purchase_date        = m_purchaseDate->date().toString("yyyy-MM-dd");
    a.purchase_price       = m_purchasePrice->value();
    a.warranty_expiry      = m_warrantyExpiry->date().toString("yyyy-MM-dd");
    a.status               = statusFromString(m_status->currentText());
    a.assigned_employee_id = m_assignedTo->currentData().toInt();
    return a;
}

// ── Slots ─────────────────────────────────────────────────────────────────────

void AssetFormDialog::onSave()
{
    if (!validateForm()) return;
    Asset a = collectFormData();

    int newId = -1;
    bool ok;
    if (m_editAssetId < 0) {
        newId = m_assetService.create(a);
        ok = newId >= 0;
    } else {
        ok = m_assetService.update(a);
    }

    if (!ok) {
        const QString reason = m_assetService.lastError().isEmpty()
            ? "Failed to save asset. Please try again."
            : m_assetService.lastError();
        QMessageBox::warning(this, "Could Not Save Asset", reason);
        return;
    }

    // ── Sync the assignments table ────────────────────────────────────────
    // The assets table tracks status; assignments tracks the relational link.
    // Without this, ASSIGNED TO always shows "Unassigned" even when
    // assets.status = 'assigned', because the JOIN finds no matching row.
    const int assetId  = (m_editAssetId < 0) ? newId : m_editAssetId;
    const int empId    = a.assigned_employee_id;

    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery q(db);

    // Always clear any prior active assignment for this asset first
    q.prepare("UPDATE assignments SET returned_date = date('now') "
              "WHERE asset_id = :aid "
              "  AND (returned_date IS NULL OR returned_date = '')");
    q.bindValue(":aid", assetId);
    q.exec(); // non-fatal if no rows affected

    if (empId > 0 && a.status == AssetStatus::Assigned) {
        // Insert fresh assignment row
        q.prepare("INSERT INTO assignments "
                  "  (asset_id, employee_id, assigned_date, notes, created_at) "
                  "VALUES "
                  "  (:aid, :eid, date('now'), '', datetime('now'))");
        q.bindValue(":aid", assetId);
        q.bindValue(":eid", empId);
        if (!q.exec())
            qWarning() << "AssetFormDialog: assignment INSERT failed:"
                       << q.lastError().text();
    }
    // ─────────────────────────────────────────────────────────────────────

    accept();
}

void AssetFormDialog::onCancel() { reject(); }

// ── Static helpers ────────────────────────────────────────────────────────────

QLineEdit* AssetFormDialog::makeInput(const QString& placeholder)
{
    auto* w = new QLineEdit();
    w->setPlaceholderText(placeholder);
    w->setMinimumHeight(36);
    return w;
}

QLabel* AssetFormDialog::makeLabel(const QString& text)
{
    auto* lbl = new QLabel(text);
    return lbl;
}