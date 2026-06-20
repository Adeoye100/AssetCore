#include "assetformdialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QMessageBox>
#include <QFileDialog>

// ── Constructors ─────────────────────────────────────────────────────────────

AssetFormDialog::AssetFormDialog(QWidget* parent)
    : QDialog(parent), m_editAssetId(-1)
{
    setWindowTitle("Add Asset");
    setMinimumWidth(560);
    setupUi();
    populateCombos();
}

AssetFormDialog::AssetFormDialog(int assetId, QWidget* parent)
    : QDialog(parent), m_editAssetId(assetId)
{
    setWindowTitle("Edit Asset");
    setMinimumWidth(560);
    setupUi();
    populateCombos();
    loadAsset(assetId);
}

// ── UI setup ─────────────────────────────────────────────────────────────────

void AssetFormDialog::setupUi()
{
    auto* vl = new QVBoxLayout(this);
    vl->setSpacing(12);

    auto* form = new QFormLayout();
    form->setLabelAlignment(Qt::AlignRight);

    m_assetTag       = makeInput("e.g. AST-001");
    m_name           = makeInput("Asset name");
    m_serialNumber   = makeInput("Serial number");
    m_category       = new QComboBox(this);
    m_purchaseDate   = new QDateEdit(QDate::currentDate(), this);
    m_purchaseDate->setCalendarPopup(true);
    m_purchasePrice  = new QDoubleSpinBox(this);
    m_purchasePrice->setRange(0, 10000000);
    m_purchasePrice->setPrefix("N ");
    m_vendor         = makeInput("Vendor name");
    m_warrantyExpiry = new QDateEdit(this);
    m_warrantyExpiry->setCalendarPopup(true);
    m_location       = makeInput("Location");
    m_assignedTo     = new QComboBox(this);
    m_status         = new QComboBox(this);
    m_status->addItems({"active", "assigned", "maintenance", "retired"});
    m_notes          = new QTextEdit(this);
    m_notes->setMaximumHeight(80);

    form->addRow(makeLabel("Asset Tag *"),    m_assetTag);
    form->addRow(makeLabel("Name *"),         m_name);
    form->addRow(makeLabel("Serial No."),     m_serialNumber);
    form->addRow(makeLabel("Category"),       m_category);
    form->addRow(makeLabel("Purchase Date"),  m_purchaseDate);
    form->addRow(makeLabel("Price"),          m_purchasePrice);
    form->addRow(makeLabel("Vendor"),         m_vendor);
    form->addRow(makeLabel("Warranty"),       m_warrantyExpiry);
    form->addRow(makeLabel("Location"),       m_location);
    form->addRow(makeLabel("Assigned To"),    m_assignedTo);
    form->addRow(makeLabel("Status"),         m_status);
    form->addRow(makeLabel("Notes"),          m_notes);
    vl->addLayout(form);

    auto* btns = new QDialogButtonBox(
        QDialogButtonBox::Save | QDialogButtonBox::Cancel, this);
    m_saveBtn   = btns->button(QDialogButtonBox::Save);
    m_cancelBtn = btns->button(QDialogButtonBox::Cancel);
    vl->addWidget(btns);

    connect(m_saveBtn,   &QPushButton::clicked, this, &AssetFormDialog::onSave);
    connect(m_cancelBtn, &QPushButton::clicked, this, &AssetFormDialog::onCancel);
}

// ── Data population ───────────────────────────────────────────────────────────

void AssetFormDialog::populateCombos()
{
    QList<Category> cats = m_categoryService.getAll();
    m_category->addItem("-- Select Category --", 0);
    for (const auto& c : cats)
        m_category->addItem(c.name, c.id);

    QList<Employee> emps = m_employeeService.getActiveForCombo();
    m_assignedTo->addItem("-- Unassigned --", 0);
    for (const auto& e : emps)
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
    return ok;
}

void AssetFormDialog::setFieldError(QWidget* field, bool hasError)
{
    field->setProperty("hasError", hasError);
    field->style()->unpolish(field);
    field->style()->polish(field);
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

    if (ok) {
        accept();
    } else {
        QMessageBox::critical(this, "Error",
            "Failed to save asset.\n\n"
            "Check Application Output for the exact database error "
            "(AssetService::create failed: ...).");
    }
}

void AssetFormDialog::onCancel() { reject(); }

void AssetFormDialog::onBrowseImage()
{
    m_imagePath = QFileDialog::getOpenFileName(
        this, "Select Image", QString(),
        "Images (*.png *.jpg *.jpeg *.webp)");
}

// ── Static helpers ────────────────────────────────────────────────────────────

QLineEdit* AssetFormDialog::makeInput(const QString& placeholder)
{
    auto* w = new QLineEdit();
    w->setPlaceholderText(placeholder);
    return w;
}

QLabel* AssetFormDialog::makeLabel(const QString& text)
{
    return new QLabel(text);
}
