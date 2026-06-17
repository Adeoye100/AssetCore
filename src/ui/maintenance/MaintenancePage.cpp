#include "MaintenancePage.h"
#include <QVBoxLayout>
#include <QLabel>

MaintenancePage::MaintenancePage(QWidget* parent)
    : QWidget(parent)
{
    auto* layout = new QVBoxLayout(this);
    layout->addWidget(new QLabel("Maintenance — coming in Phase Qt-5", this));
}
