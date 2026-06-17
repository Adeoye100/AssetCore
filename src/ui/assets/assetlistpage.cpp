#include "assetlistpage.h"
#include <QVBoxLayout>
#include <QLabel>
AssetListPage::AssetListPage(QWidget* parent) : QWidget(parent)
{
    auto* l = new QVBoxLayout(this);
    auto* lbl = new QLabel("Assets", this);
    lbl->setStyleSheet("color:#F5F5F5;font-size:20px;padding:24px;");
    l->addWidget(lbl);
    l->addStretch();
}
void AssetListPage::refresh() {}
void AssetListPage::filterByText(const QString&) {}
