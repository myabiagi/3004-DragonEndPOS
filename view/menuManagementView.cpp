#include "menuManagementView.h"
#include "ui_menuManagementView.h"

#include "menuItem.h"
#include "viewFormatting.h"

#include <QHeaderView>
#include <QTimer>
#include <QInputDialog>
#include <QLineEdit>
#include <QRegularExpression>
#include <QSignalBlocker>
#include <QStringList>
#include <QTableWidgetItem>
#include <QVariant>
#include <limits>

namespace {
  enum MenuColumn {
    CategoryColumn = 0,
    NameColumn,
    PriceColumn,
    IngredientsColumn
  };
}

MenuManagementView::MenuManagementView(QWidget* parent)
  : QWidget(parent), ui(new Ui::MenuManagementView) {
  ui->setupUi(this);
  ui->menuTable->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
  ui->menuTable->horizontalHeader()->setSectionResizeMode(IngredientsColumn, QHeaderView::Stretch);
  ui->menuTable->verticalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
  connect(ui->menuTable->horizontalHeader(), &QHeaderView::sectionResized, this,
      [this](int, int, int) {
        QTimer::singleShot(0, this, [this]() {
          ui->menuTable->resizeRowsToContents();
        });
      });
  clear();
}

void MenuManagementView::showEvent(QShowEvent* event) {
  QWidget::showEvent(event);
  QTimer::singleShot(0, this, [this]() {
    ui->menuTable->resizeRowsToContents();
  });
}

MenuManagementView::~MenuManagementView() {
  delete ui;
}

void MenuManagementView::showMenuItems(const std::vector<std::shared_ptr<MenuItem>>& items) {
  clear();
  QSignalBlocker blocker(ui->menuTable);

  // group items in the same category order as the customer menu
  const MenuCategory categories[] = {
    MenuCategory::Sandwich,
    MenuCategory::HotBeverage,
    MenuCategory::ColdBeverage
  };

  for (MenuCategory category : categories) {
    for (const std::shared_ptr<MenuItem>& menuItem : items) {
      if (menuItem == nullptr || menuItem->getCategory() != category)
        continue;

      QStringList ingredients;
      for (const IngredientRequirement& requirement : menuItem->getIngredientRequirements()) {
        if (requirement.getIngredient() == nullptr)
          continue;

        ingredients << QStringLiteral("%1: %2 %3")
          .arg(requirement.getIngredient()->getName())
          .arg(ViewFormatting::quantity(requirement.getQuantity()))
          .arg(requirement.getUnit()).trimmed();
      }

      const int row = ui->menuTable->rowCount();
      ui->menuTable->insertRow(row);

      QTableWidgetItem* nameItem = new QTableWidgetItem(menuItem->getName());
      nameItem->setData(Qt::UserRole, menuItem->getId());
      QTableWidgetItem* priceItem = new QTableWidgetItem(ViewFormatting::money(menuItem->getPriceCents()));
      priceItem->setData(Qt::UserRole, menuItem->getPriceCents());

      ui->menuTable->setItem(row, CategoryColumn, new QTableWidgetItem(ViewFormatting::categoryName(category)));
      ui->menuTable->setItem(row, NameColumn, nameItem);
      ui->menuTable->setItem(row, PriceColumn, priceItem);
      ui->menuTable->setItem(row, IngredientsColumn, new QTableWidgetItem(ingredients.join(QStringLiteral("\n"))));
    }
  }

  ui->menuTable->resizeRowsToContents();
}

void MenuManagementView::showMessage(const QString& message, bool isError) {
  ui->messageLabel->setStyleSheet(isError ? QStringLiteral("color: #c62828;") : QStringLiteral("color: #2e7d32;"));
  ui->messageLabel->setText(message);
}

void MenuManagementView::clear() {
  QSignalBlocker blocker(ui->menuTable);
  ui->menuTable->setRowCount(0);
  ui->changePriceButton->setEnabled(false);
  ui->messageLabel->clear();
}

int MenuManagementView::selectedRow() const {
  const QList<QTableWidgetItem*> selected = ui->menuTable->selectedItems();
  return selected.isEmpty() ? -1 : selected.first()->row();
}

void MenuManagementView::on_menuTable_itemSelectionChanged() {
  ui->changePriceButton->setEnabled(selectedRow() != -1);
}

void MenuManagementView::on_changePriceButton_clicked() {
  const int row = selectedRow();

  if (row == -1)
    return;

  const int menuItemId = ui->menuTable->item(row, NameColumn)->data(Qt::UserRole).toInt();
  const int currentPrice = ui->menuTable->item(row, PriceColumn)->data(Qt::UserRole).toInt();
  bool accepted = false;
  const QString input = QInputDialog::getText(this, tr("Change Menu Item Price"),
    tr("Enter the new price for %1 (in dollars):").arg(ui->menuTable->item(row, NameColumn)->text()),
    QLineEdit::Normal, QString::number(currentPrice / 100.0, 'f', 2), &accepted).trimmed();

  if (!accepted)
    return;

  // validate the original text before converting it, so extra decimals are not rounded
  const QRegularExpression pricePattern(QStringLiteral("^[0-9]+(?:\\.[0-9]{1,2})?$"));
  if (!pricePattern.match(input).hasMatch()) {
    showMessage(tr("Invalid price. Enter a positive amount with at most two decimal places and within the supported range."), true);
    return;
  }

  const QStringList parts = input.split(QLatin1Char('.'));
  bool valid = false;
  const qint64 dollars = parts.at(0).toLongLong(&valid);
  const int maximum = std::numeric_limits<int>::max();

  if (!valid || dollars > maximum / 100) {
    showMessage(tr("Invalid price. Enter a positive amount with at most two decimal places and within the supported range."), true);
    return;
  }

  const int fraction = parts.size() == 2 ? parts.at(1).leftJustified(2, QLatin1Char('0')).toInt() : 0;
  const qint64 priceCents = dollars * 100 + fraction;

  if (priceCents <= 0 || priceCents > maximum) {
    showMessage(tr("Invalid price. Enter a positive amount with at most two decimal places and within the supported range."), true);
    return;
  }

  emit priceUpdateRequested(menuItemId, static_cast<int>(priceCents));
}
