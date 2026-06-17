#include "AssignmentPage.h"
#include <QVBoxLayout>
#include <QLabel>
AssignmentPage::AssignmentPage(QWidget* parent) : QWidget(parent)
{
    auto* l = new QVBoxLayout(this);
    auto* lbl = new QLabel("Assignments", this);
    lbl->setStyleSheet("color:#F5F5F5;font-size:20px;padding:24px;");
    l->addWidget(lbl);
    l->addStretch();
}
void AssignmentPage::refresh() {}
