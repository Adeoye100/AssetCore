#pragma once
#include <QDialog>
#include <QLineEdit>
#include <QComboBox>
#include <QDateEdit>
#include <QDoubleSpinBox>
#include <QTextEdit>
#include <QPushButton>
#include <QLabel>
#include "../../core/Types.h"
#include "../../services/AssetService.h"
#include "../../services/CategoryService.h"
#include "../../services/employeeservice.h"

class AssetFormDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AssetFormDialog(QWidget* parent = nullptr);
    explicit AssetFormDialog(int assetId, QWidget* parent = nullptr);

private slots:
    void onSave();
    void onCancel();
    void onBrowseImage();

private:
    void  setupUi();
    void  populateCombos();
    void  loadAsset(int id);
    bool  validateForm();
    void  setFieldError(QWidget* field, bool hasError);
    Asset collectFormData() const;

    static QLineEdit* makeInput(const QString& placeholder = "");
    static QLabel*    makeLabel(const QString& text);

    // Form fields
    QLineEdit*      m_assetTag      = nullptr;
    QLineEdit*      m_name          = nullptr;
    QLineEdit*      m_serialNumber  = nullptr;
    QComboBox*      m_category      = nullptr;
    QDateEdit*      m_purchaseDate  = nullptr;
    QDoubleSpinBox* m_purchasePrice = nullptr;
    QLineEdit*      m_vendor        = nullptr;
    QDateEdit*      m_warrantyExpiry= nullptr;
    QLineEdit*      m_location      = nullptr;
    QComboBox*      m_assignedTo    = nullptr;
    QComboBox*      m_status        = nullptr;
    QTextEdit*      m_notes         = nullptr;
    QLabel*         m_imagePathLabel= nullptr;
    QPushButton*    m_imageBrowseBtn= nullptr;

    // Action buttons
    QPushButton*    m_saveBtn   = nullptr;
    QPushButton*    m_cancelBtn = nullptr;

    // State
    int     m_editAssetId = -1;
    QString m_imagePath;

    // Services
    AssetService    m_assetService;
    CategoryService m_categoryService;
    EmployeeService m_employeeService;
};
