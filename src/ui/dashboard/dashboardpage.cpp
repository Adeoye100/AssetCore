#include "dashboardpage.h"
#include <QVBoxLayout>
#include <QLabel>
DashboardPage::DashboardPage(QWidget* parent) : QWidget(parent)
{
    auto* l = new QVBoxLayout(this);
    auto* lbl = new QLabel("Dashboard", this);
    lbl->setStyleSheet("color:#F5F5F5;font-size:20px;padding:24px;");
    l->addWidget(lbl);
    l->addStretch();
}
void DashboardPage::refresh() {}
