//---------------------------------------------------------------------------------------
//
//  Module: datainputdialog.h
//
//---------------------------------------------------------------------------------------
#ifndef DATAINPUTDIALOG_H
#define DATAINPUTDIALOG_H

//---------------------------------------------------------------------------------------
//
//  Header files
//
//---------------------------------------------------------------------------------------
//#include "appsettings.h"
#include "AutoCost.h"
#include "appsettingdatamodel.h"
#include "datainputmodel.h"
#include "electricitycostinputmodel.h"

#include <QDialog>
#include <QString>
#include <QTime>
#include <QVector>

//---------------------------------------------------------------------------------------
//
//  Extra class definitions for the buttonbox in the dialog
//
//---------------------------------------------------------------------------------------
class QDialogButtonBox;
class QAbstractButton;
class QLineEdit;
class QLabel;
class QStatusBar;

//---------------------------------------------------------------------------------------
//
//  Class DataInputDialog definitions
//
//---------------------------------------------------------------------------------------
namespace Ui {
class DataInputDialog;
}

class DataInputDialog : public QDialog,
                        public AppSettingDataModel
{
    Q_OBJECT

public:
    explicit DataInputDialog(QWidget *parent = nullptr,
                      AppSettingDataModel *AppConfig = nullptr);
    ~DataInputDialog();

    //---------------------------------------------------------------------------------------
    //
    //  Getter and Setter Methods
    //
    //---------------------------------------------------------------------------------------
    bool getBClosePressed() const;

    //-----------------------------------------------------------------------------------
    //
    //  Public methods
    //
    //-----------------------------------------------------------------------------------
    void resetDialog();

signals:
    void signLoadElectricityDefaults();//  Signal show default electricity input


private slots:
    void loadElectricityDefaults(); //  Show defaults electricity input

    //-----------------------------------------------------------------------------------
    //
    //  Slots of dialog
    //
    void slotButtonBoxClicked(QAbstractButton *button);
    void slotRecordDateChanged(const QDate &date);
    void slotAccuPercentageStartEditingFinished();
    void slotAccuPercentageEndEditingFinished();
    void slotKWhMaxEditingFinished();
    void slotMillageEditingFinished();
    void slotTotalKWhEditingFinished();
    void slotAccessoriesClicked();
    void slotElectricityToggled(bool checked);
    void slotOtherClicked();
    void slotPeriodicClicked();
    void slotPublicLoadSessionToggled(bool checked);
    void slotStartTimeChanged(const QTime &time);

private:
    Ui::DataInputDialog *ui;

    //-----------------------------------------------------------------------------------
    //
    //  Other methods
    //
    void calcCostNonPublicElectricity();
    void calcNonPublicLoadPerSession(int iColNbChanged);
    void enableElectricityFieldsNonPublic();
    void enableElectricityFieldsPublic();
    void enableNonElectricityFields();
    void getStartTime();
    void retrieveData();
    void showStatus(const QString &message, int timeoutMs = 5000);
    void storeData();

    //-----------------------------------------------------------------------------------
    //
    //  Private class wide variables
    //
    bool
        bClosePressed = false,
        bFirstLoadPeriodChanged = false,
        bPublicLoadSession = false,
        bStartLoadTimeChanged = false;

    const int
        iMaxNbElectricityPeriods = 10;

    double
        dAmount = 0.0,          // Amount of the record
        dDefaultKWh = -1.0,   // default amount load during 1 hour
        dKWhPeriod[10],   // KWh loaded during a given period, must be dynamic !!!!!!
        dKWhPrice[10],    // Price of KWh during given period, must be dynamic !!!!!
        dTotalKWh = 0.0;        // total amount of KWh loaded during load session

    int
        iAccuEndPercentage = -1,    // default value for a load session
        iAccuStartPercentage = 0,
        iCostType = 0,
        iMillage = 0,
        iStartHour = 0,
        iStartMinute = 0;

    QDate
        daRecordDate;

    QString
        strDate = "",
        strDateFormat = "dd-MM-yyyy",
        strDescription = "",
        strStartTime = "",
        strStartTimeFormat = "HH:mm";

    QTime
        tiStartTime;

    DataInputModel *dbData;

    AppSettingDataModel* ApplicationConfiguration = nullptr;
    ElectricityCostInputModel *ElectricityCostModel = nullptr;

    QStatusBar *DataInputDialogStatusBar = nullptr;

};

#endif // DATAINPUTDIALOG_H
