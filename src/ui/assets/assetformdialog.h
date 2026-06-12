#ifndef ASSETFORMDIALOG_H
#define ASSETFORMDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QComboBox>
#include <QDateEdit>
#include <QDoubleSpinBox>
#include <QTextEdit>
#include <QPushButton>
#include <QLabel>
#include "../core/Types.h"
#include "../services/AssetService.h"
#include "../services/CategoryService.h"
#include "../services/EmployeeService.h"

/**
 * AssetFormDialog — modal dialog for creating and editing assets.
 * Handles both create (assetId = -1) and edit modes.
 * Two-column form layout mirrors the web AssetForm.tsx.
 *
 * Mirror of: client/src/routes/assets/AssetForm.tsx
 *            + shadcn/ui Dialog
 */
class AssetFormDialog : public QDialog
{
    Q_OBJECT

public:
    // Create mode
    explicit AssetFormDialog(QWidget* parent = nullptr);
    // Edit mode — pre-populates fields from existing asset
    explicit AssetFormDialog(int assetId, QWidget* parent = nullptr);

private slots:
    void onSave();
    void onCancel();
    void onBrowseImage();

private:
    // Form fields — left column
    QLineEdit*      m_assetTag;
    QLineEdit*      m_name;
    QLineEdit*      m_serialNumber;
    QComboBox*      m_category;
    QDateEdit*      m_purchaseDate;
    QDoubleSpinBox* m_purchasePrice;
    QLineEdit*      m_vendor;
    QDateEdit*      m_warrantyExpiry;

    // Form fields — right column
    QLineEdit*      m_location;
    QComboBox*      m_assignedTo;
    QComboBox*      m_status;
    QTextEdit*      m_notes;
    QLabel*         m_imagePathLabel;
    QPushButton*    m_imageBrowseBtn;

    // Action buttons
    QPushButton*    m_saveBtn;
    QPushButton*    m_cancelBtn;

    // State
    int             m_editAssetId = -1;
    QString         m_imagePath;

    // Services
    AssetService    m_assetService;
    CategoryService m_categoryService;
    EmployeeService m_employeeService;

    void setupUi();
    void populateCombos();
    void loadAsset(int id);
    bool validateForm();
    void setFieldError(QWidget* field, bool hasError);
    Asset collectFormData() const;

    static QLineEdit*      makeInput (const QString& placeholder = "");
    static QLabel*         makeLabel (const QString& text);
};

#endif // ASSETFORMDIALOG_H