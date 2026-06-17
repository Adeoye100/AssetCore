#pragma once
#include <QWidget>
#include <QString>
class AssetListPage : public QWidget {
    Q_OBJECT
public:
    explicit AssetListPage(QWidget* parent = nullptr);
    void refresh();
    void filterByText(const QString& text);
};
