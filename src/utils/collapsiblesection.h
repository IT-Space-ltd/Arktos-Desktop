/*
 * Copyright 2026 Arktos Browser - IT-Space
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor,
 * Boston, MA  02110-1301  USA
 */

#ifndef COLLAPSIBLESECTION_H
#define COLLAPSIBLESECTION_H

#include <qgroupbox.h>
#include <qtoolbutton.h>
#include <qboxlayout.h>

namespace CollapsibleSection {

inline QToolButton *attach(QGroupBox *body, bool expanded)
{
    if (!body || !body->parentWidget()
        || !body->parentWidget()->layout())
        return nullptr;
    QVBoxLayout *layout =
        qobject_cast<QVBoxLayout *>(body->parentWidget()->layout());
    if (!layout)
        return nullptr;
    const int index = layout->indexOf(body);
    if (index < 0)
        return nullptr;

    QToolButton *header = new QToolButton(body->parentWidget());
    header->setObjectName(body->objectName()
                          + QLatin1String("Disclosure"));
    header->setText(body->title());
    header->setAccessibleName(body->title());
    header->setAutoRaise(true);
    header->setCheckable(true);
    header->setChecked(expanded);
    header->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    header->setArrowType(expanded ? Qt::DownArrow : Qt::RightArrow);
    header->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    body->setTitle(QString());
    body->setVisible(expanded);
    layout->insertWidget(index, header);

    QObject::connect(header, &QToolButton::toggled, body,
                     [header, body](bool on) {
        header->setArrowType(on ? Qt::DownArrow : Qt::RightArrow);
        body->setVisible(on);
    });
    return header;
}

inline void syncTitle(QGroupBox *body)
{
    if (!body || body->title().isEmpty() || !body->parentWidget())
        return;
    QToolButton *header = body->parentWidget()->findChild<QToolButton *>(
        body->objectName() + QLatin1String("Disclosure"),
        Qt::FindDirectChildrenOnly);
    if (!header)
        return;
    header->setText(body->title());
    header->setAccessibleName(body->title());
    body->setTitle(QString());
}

} // namespace CollapsibleSection

#endif // COLLAPSIBLESECTION_H
