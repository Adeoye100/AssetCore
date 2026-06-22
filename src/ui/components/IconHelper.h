// src/ui/components/IconHelper.h
#pragma once
#include <QLabel>
#include <QPixmap>
#include <QIcon>
#include <QString>

namespace AssetIcon {

/**
 * Returns a QLabel displaying an SVG icon from Qt resources.
 * @param resourcePath  e.g. ":/icons/dashboard.svg"
 * @param size          pixel size (square), default 18
 * @param parent        parent widget
 */
inline QLabel* iconLabel(const QString& resourcePath,
                         int size = 18,
                         QWidget* parent = nullptr)
{
    auto* label = new QLabel(parent);
    QPixmap px(resourcePath);
    if (!px.isNull())
        label->setPixmap(px.scaled(size, size,
                                   Qt::KeepAspectRatio,
                                   Qt::SmoothTransformation));
    label->setFixedSize(size, size);
    label->setStyleSheet("background:transparent;");
    return label;
}

/**
 * Returns a QIcon suitable for QPushButton::setIcon()
 * or QListWidgetItem::setIcon().
 */
inline QIcon icon(const QString& resourcePath, int size = 18)
{
    return QIcon(QPixmap(resourcePath).scaled(size, size,
                Qt::KeepAspectRatio, Qt::SmoothTransformation));
}

} // namespace AssetIcon
