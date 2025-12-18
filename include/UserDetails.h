#ifndef USERDETAILS_H
#define USERDETAILS_H

#include <QWidget>
#include <QListWidget>
#include <QTableWidget>
#include <QLabel>

class UserDetails : public QWidget {
    Q_OBJECT

public:
    UserDetails(QWidget *parent = nullptr);
    void selectUser(int userId);

private slots:
    void loadUsers();
    void onUserSelected();
    void loadPurchases(int userId);

private:
    QListWidget *userList;
    QTableWidget *purchaseTable;
    QLabel *totalLabel;
};

#endif