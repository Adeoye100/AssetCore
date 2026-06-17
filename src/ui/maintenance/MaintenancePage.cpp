#include "MaintenancePage.h"
#include <QVBoxLayout>
#include <QLabel>
MaintenancePage::MaintenancePage(QWidget* parent) : QWidget(parent)
{
    auto* l = new QVBoxLayout(this);
    auto* lbl = new QLabel("Maintenance", this);
    lbl->setStyleSheet("color:#F5F5F5;font-size:20px;padding:24px;");
    l->addWidget(lbl);
    l->addStretch();
}
void MaintenancePage::refresh() {}
