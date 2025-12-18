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
    int getSelectedUserId() const;

public slots:
    void loadUsers();
    void refreshCurrentPurchases();

private slots:
    void onUserSelected();
    void loadPurchases(int userId);

private:
    QListWidget *userList;
    QTableWidget *purchaseTable;
    QLabel *totalLabel;
};

#endif