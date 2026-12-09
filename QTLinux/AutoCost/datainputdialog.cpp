//---------------------------------------------------------------------------------------
//
//  Module: datainputdialog.cpp
//
//---------------------------------------------------------------------------------------
//
//  Header files in not already included in datainputdialog.h
//
//---------------------------------------------------------------------------------------
#include "datainputdialog.h"
#include "ui_datainputdialog.h"

#include <QAbstractButton>
#include <QDialogButtonBox>
#include <QStatusBar>

#include <QDebug>

//---------------------------------------------------------------------------------------
//
//  DataInputDialog default constructor
//
//---------------------------------------------------------------------------------------
DataInputDialog::DataInputDialog(QWidget *parent,
                                AppSettingDataModel *AppnConf)
    : QDialog(parent),
    ui(new Ui::DataInputDialog)
{

    ui->setupUi(this);

    //-----------------------------------------------------------------------------------
    //
    //  Setup the slots for the dialog
    //
    connect(ui->buttonBox, &QDialogButtonBox::clicked,
            this, &DataInputDialog::slotButtonBoxClicked);
    connect(ui->deRecordDate, &QDateEdit::dateChanged,
            this, &DataInputDialog::slotRecordDateChanged);
    connect(ui->lnAccuPercentageStart, &QLineEdit::editingFinished,
            this, &DataInputDialog::slotAccuPercentageStartEditingFinished);
    connect(ui->lnAccuPercentageEnd, &QLineEdit::editingFinished,
            this, &DataInputDialog::slotAccuPercentageEndEditingFinished);
    connect(ui->lnKWhMax, &QLineEdit::editingFinished,
            this, &DataInputDialog::slotKWhMaxEditingFinished);
    connect(ui->lnMillage, &QLineEdit::editingFinished,
            this, &DataInputDialog::slotMillageEditingFinished);
    connect(ui->lnTotalKWh, &QLineEdit::editingFinished,
            this, &DataInputDialog::slotTotalKWhEditingFinished);
    connect(ui->rbAccessoires, &QRadioButton::clicked,
            this, &DataInputDialog::slotAccessoriesClicked);
    connect(ui->rbElectricity, &QRadioButton::toggled,
            this, &DataInputDialog::slotElectricityToggled);
    connect(ui->rbOther, &QRadioButton::clicked,
            this, &DataInputDialog::slotOtherClicked);
    connect(ui->rbPeriodic, &QRadioButton::clicked,
            this, &DataInputDialog::slotPeriodicClicked);
    connect(ui->rbPublicLoadSession, &QRadioButton::toggled,
            this, &DataInputDialog::slotPublicLoadSessionToggled);
    connect(ui->teStartTime, &QTimeEdit::userTimeChanged,
            this, &DataInputDialog::slotStartTimeChanged);

    //-----------------------------------------------------------------------------------
    //
    //  ElectricityCostInputModel
    //  - Create
    //  - Load data
    //  - set data model
    //  - configure view
    //
    ElectricityCostModel = new ElectricityCostInputModel(this);
    ui->tblElectricityCostInput->setModel(ElectricityCostModel);

    //-----------------------------------------------------------------------------------
    //
    //  Create a status bar
    //  Status bar along the bottom edge. The dialog is grown by the bar height
    //  because the .ui layout uses absolute geometry.
    //
    DataInputDialogStatusBar = new QStatusBar(this);
    DataInputDialogStatusBar->setSizeGripEnabled(false);
    const int barHeight = 22;
    resize(width(), height() + barHeight);
    DataInputDialogStatusBar->setGeometry(0, height() - barHeight, width(), barHeight);
    DataInputDialogStatusBar->showMessage(tr("Ready"));

    //-----------------------------------------------------------------------------------
    //
    //  Disable all input fields except the cost type selection
    //  To prevent input without a cost type selection
    //
    ui->deRecordDate->setEnabled(false);
    ui->lnDescription->setEnabled(false);
    ui->lnAmount->setEnabled(false);

    ui->rbPublicLoadSession->setEnabled(false);
    ui->lnAccuPercentageEnd->setEnabled(false);
    ui->lnAccuPercentageStart->setEnabled(false);
    ui->lnKWhMax->setEnabled(false);
    ui->lnMillage->setEnabled(false);
    ui->lnTotalKWh->setEnabled(false);
    ui->teStartTime->setEnabled(false);

    //-----------------------------------------------------------------------------------
    //
    //  Load application configuration
    //
    ApplicationConfiguration = AppnConf;

    //-----------------------------------------------------------------------------------
    //
    //  Setup signal slot configuration
    //
    connect(this, &DataInputDialog::signLoadElectricityDefaults,
            this, &DataInputDialog::loadElectricityDefaults);

    //-----------------------------------------------------------------------------------
    //
    //  Preload fields
    //
    //-----------------------------------------------------------------------------------
    //
    //  Date and time field and label
    //
    ui->deRecordDate->setDisplayFormat(strDateFormat);
    ui->teStartTime->setDisplayFormat(strStartTimeFormat);

    //-----------------------------------------------------------------------------------
    //
    //  Set the radiobutton id's
    //
    ui->CostButtonGroup->setId(ui->rbPeriodic, 1);
    ui->CostButtonGroup->setId(ui->rbElectricity, 2);
    ui->CostButtonGroup->setId(ui->rbOther, 3);
    ui->CostButtonGroup->setId(ui->rbAccessoires, 4);

    //-----------------------------------------------------------------------------------
    //
    //  Fill the dialog with the default values
    //
    resetDialog();

    //-----------------------------------------------------------------------------------
    //
    //  Create tablemodel
    //  Move to the signal slot loadElectricityDefaults
    //
    // ElectricityCostModel = new ElectricityCostInputModel(this);
    // ElectricityCostModel->loadDataDefault();
    // ui->tblElectricityCostInput->setModel(ElectricityCostModel);

    //-----------------------------------------------------------------------------------
    //
    //  Format table
    //
    ui->tblElectricityCostInput->setAlternatingRowColors(true);
    ui->tblElectricityCostInput->setColumnWidth(ElectricityCostInputHour, 55);
    ui->tblElectricityCostInput->setColumnWidth(ElectricityCostInputHour00, 55);
    ui->tblElectricityCostInput->setColumnWidth(ElectricityCostInputKWh00, 55);
    ui->tblElectricityCostInput->setColumnWidth(ElectricityCostInputHour15, 55);
    ui->tblElectricityCostInput->setColumnWidth(ElectricityCostInputKWh15, 55);
    ui->tblElectricityCostInput->setColumnWidth(ElectricityCostInputHour30, 55);
    ui->tblElectricityCostInput->setColumnWidth(ElectricityCostInputKWh30, 55);
    ui->tblElectricityCostInput->setColumnWidth(ElectricityCostInputHour45, 55);
    ui->tblElectricityCostInput->setColumnWidth(ElectricityCostInputKWh45, 55);
}

//---------------------------------------------------------------------------------------
//
//  DataInputDialog default destructor
//
//---------------------------------------------------------------------------------------
DataInputDialog::~DataInputDialog()
{
    delete ui;
    qDebug() << "DataInputDialog destructor called";
}

//---------------------------------------------------------------------------------------
//
//  Class methods
//
//---------------------------------------------------------------------------------------
//
//  calcCostNonPublicElectricity
//
//  Calculate non-pulbic electricity load session cost and show it in dialog
//
//---------------------------------------------------------------------------------------
void DataInputDialog::calcCostNonPublicElectricity()
{
    dAmount = 0.0;
    for (int iCnt1 = 0; iCnt1 < iMaxNbElectricityPeriods; iCnt1++)
    {
        dAmount = dAmount + (dKWhPeriod[iCnt1] * dKWhPrice[iCnt1]);
    }
    ui->lnAmount->setText(QString::number(dAmount,'f', 2));
}

//---------------------------------------------------------------------------------------
//
//  calcNonPublicLoadPerSession
//
//  (Re)colculate non-public electricity load session load per period
//
//  Input:
//      - iColNbChanged: number of the period that is changed, next periods will
//        be recalculated
//
//---------------------------------------------------------------------------------------
void DataInputDialog::calcNonPublicLoadPerSession(int iColNbChanged)
{
    //-----------------------------------------------------------------------------------
    //
    //  local variables
    //
    double dSubTotalKWh = 0.0,
        dRestKWh = 0.0;

    int iCnt1 = 0;

    //-----------------------------------------------------------------------------------
    //
    //  (Re)calc amount from start untill and including period that is changed
    //
    iCnt1 = 0;
    while (iCnt1 <= iColNbChanged)
    {
        dSubTotalKWh += dKWhPeriod[iCnt1];
        iCnt1++;
    }

    //-----------------------------------------------------------------------------------
    //
    //  Calc the amount of the first period
    //  If the first period is set manually then no action
    //
    if (iColNbChanged == 0)
    {
        if ((bFirstLoadPeriodChanged)||(bStartLoadTimeChanged))
        {
            dKWhPeriod[0] = dDefaultKWh * (static_cast<double>(60 - iStartMinute)/60);
            dKWhPeriod[0] = std::round(dKWhPeriod[0] * 1000) / 1000;
            bFirstLoadPeriodChanged = false;
            bStartLoadTimeChanged = false;
        }
        dSubTotalKWh = dKWhPeriod[0];
        iCnt1 = 1;
    }
    dRestKWh = dTotalKWh - dSubTotalKWh;

    //-----------------------------------------------------------------------------------
    //
    //  (Re)calc the remaining periods, overwrite value with default
    //
    while ((dRestKWh >= dDefaultKWh) && (iCnt1 < (iMaxNbElectricityPeriods -1)))
    {
        dKWhPeriod[iCnt1] = dDefaultKWh;
        dRestKWh -= dKWhPeriod[iCnt1];
        iCnt1++;
    }

    //-----------------------------------------------------------------------------------
    //
    //  (Re)calc the last period, and if needed add an extra period
    //
    dKWhPeriod[iCnt1] = dRestKWh;
}

//---------------------------------------------------------------------------------------
//
//  enableElectricityFieldsNonPublic
//
//  Enables the fields when electricity non public is chosen
//
//---------------------------------------------------------------------------------------
void DataInputDialog::enableElectricityFieldsNonPublic()
{
    ui->deRecordDate->setEnabled(true);
    ui->lnDescription->setEnabled(true);

    ui->rbPublicLoadSession->setEnabled(true);
    ui->lnAccuPercentageEnd->setEnabled(true);
    ui->lnAccuPercentageStart->setEnabled(true);
    ui->lnKWhMax->setEnabled(true);
    ui->lnMillage->setEnabled(true);
    ui->lnTotalKWh->setEnabled(true);
    ui->teStartTime->setEnabled(true);

}
//---------------------------------------------------------------------------------------
//
//  enableElectricityFieldsPublic
//
//  Enables the fields when electricity public is chosen
//
//---------------------------------------------------------------------------------------
void DataInputDialog::enableElectricityFieldsPublic()
{
    ui->deRecordDate->setEnabled(true);
    ui->lnDescription->setEnabled(true);
    ui->lnAmount->setEnabled(true);

    ui->rbPublicLoadSession->setEnabled(true);
    ui->lnAccuPercentageEnd->setEnabled(true);
    ui->lnAccuPercentageStart->setEnabled(true);
    ui->lnKWhMax->setEnabled(false);
    ui->lnMillage->setEnabled(true);
    ui->lnTotalKWh->setEnabled(true);
    ui->teStartTime->setEnabled(false);

}

//---------------------------------------------------------------------------------------
//
//  enableNonElectricityFields
//
//  Enables the field when a othe cost type then electricity is chosen
//
//---------------------------------------------------------------------------------------
void DataInputDialog::enableNonElectricityFields()
{
    ui->deRecordDate->setEnabled(true);
    ui->lnDescription->setEnabled(true);
    ui->lnAmount->setEnabled(true);

}

//---------------------------------------------------------------------------------------
//
//  getBClosePressed
//
//---------------------------------------------------------------------------------------
bool DataInputDialog::getBClosePressed() const
{
    return bClosePressed;
}

//---------------------------------------------------------------------------------------
//
//  getStartTime
//
//  Load start time from the dialog box and set the first hour label
//
//---------------------------------------------------------------------------------------
void DataInputDialog::getStartTime()
{
    tiStartTime = ui->teStartTime->time();
    iStartHour = tiStartTime.hour();
    iStartMinute = tiStartTime.minute();
    strStartTime = tiStartTime.toString("hh:mm");

}

//---------------------------------------------------------------------------------------
//
//  Handle different responses on DataInputDialog
//
//---------------------------------------------------------------------------------------
void DataInputDialog::slotButtonBoxClicked(QAbstractButton *button)
{
    //-----------------------------------------------------------------------------------
    //
    //  Select action based on which button is clicked
    //
    QDialogButtonBox::StandardButton which = ui->buttonBox->standardButton(button);
    switch (which)
    {
    //-----------------------------------------------------------------------------------
    //
    //  Retrieve the input data and store it in the database
    //  And reset the dialog to the default again
    //
    case QDialogButtonBox::Apply:
        retrieveData();
        storeData();
        showStatus(tr("Record saved"));
        //        resetDialog();
        accept();
        break;

    //-----------------------------------------------------------------------------------
    //
    //  Close the dialog without saving possible input
    //
    case QDialogButtonBox::Cancel:
        reject();
        break;

    //-----------------------------------------------------------------------------------
    //
    //  Closes the dialog without saving possible data
    //
    //  Needs to be adjusted to save data if data is not yet stored or ask for it
    //
    case QDialogButtonBox::Close:
        bClosePressed = true;
        // retrieveData();
        // //-------------------------------------------------------------------------------
        // //
        // //  Check if there is input
        // //
        // if (strDescription.length() > 0) //Not sufficient to prevent invalid records
        // {
        //     storeData();
        // }
        accept();
        break;

    //-----------------------------------------------------------------------------------
    //
    //  Discard possible input data
    //  And reset the dialog to the default again
    //
    case QDialogButtonBox::Discard:
        resetDialog();
        break;

    default:
        break;
    }
}

//---------------------------------------------------------------------------------------
//
//  Reset the in-memory electricity input
//
//---------------------------------------------------------------------------------------
void DataInputDialog::slotRecordDateChanged(const QDate &date)
{
    if (ElectricityCostModel)
        ElectricityCostModel->loadDataDefault();
}

//---------------------------------------------------------------------------------------
//
//  on_lnAccuPercentageEnd_editingFinished
//  Slot to handle the end percentage af the accu of the loading session
//
//---------------------------------------------------------------------------------------
void DataInputDialog::slotAccuPercentageStartEditingFinished()
{
    iAccuEndPercentage = ui->lnAccuPercentageEnd->text().toInt();
}

//---------------------------------------------------------------------------------------
//
//  on_lnAccuPercentageStart_editingFinished
//  Slot to handle the start percentage af the accu of the loading session
//
//---------------------------------------------------------------------------------------
void DataInputDialog::slotAccuPercentageEndEditingFinished()
{
    iAccuStartPercentage = ui->lnAccuPercentageStart->text().toInt();
}

//---------------------------------------------------------------------------------------
//
//  Default/Max KWh load session changed
//
//---------------------------------------------------------------------------------------
void DataInputDialog::slotKWhMaxEditingFinished()
{
    dDefaultKWh = ui->lnKWhMax->text().toDouble();
    calcNonPublicLoadPerSession(0);
    calcCostNonPublicElectricity();
}

//---------------------------------------------------------------------------------------
//
//  on_lnMillage_editingFinished
//  Slot to handle the millage at the start of a load session
//
//---------------------------------------------------------------------------------------
void DataInputDialog::slotMillageEditingFinished()
{
    iMillage = ui->lnMillage->text().toInt();
}

//---------------------------------------------------------------------------------------
//
//  Loads total amount loaded and the start time set at that moment to ensure that also
//  the default time is loaded in case this is the correct time.
//
//---------------------------------------------------------------------------------------
void DataInputDialog::slotTotalKWhEditingFinished()
{
    getStartTime();
    dTotalKWh = ui->lnTotalKWh->text().toDouble();
    //-----------------------------------------------------------------------------------
    //
    //  Load the defaults for a non-public load session
    //
    if (!bPublicLoadSession)
    {
        calcNonPublicLoadPerSession(-1);    // no values set yet
        calcCostNonPublicElectricity();
    }

    //-----------------------------------------------------------------------------------
    //
    //  Load the defaults for a public load session
    //
    else
    {

    }
}

//---------------------------------------------------------------------------------------
//
//  on_rbAccessoires_clicked
//
//---------------------------------------------------------------------------------------
void DataInputDialog::slotAccessoriesClicked()
{
    iCostType = CostRecAccessory;
    enableNonElectricityFields();
}

//---------------------------------------------------------------------------------------
//
//  Handle electricity radio button
//
//---------------------------------------------------------------------------------------
void DataInputDialog::slotElectricityToggled(bool checked)
{
    if (checked)
    {
        iCostType = CostRecElectricity;
        enableElectricityFieldsNonPublic();
        emit signLoadElectricityDefaults();

        //        setElectricityDefaultNonPublic();
    }
    else
    {
        iCostType = 0;
    }
}

//---------------------------------------------------------------------------------------
//
//  on_rbOther_clicked
//
//---------------------------------------------------------------------------------------
void DataInputDialog::slotOtherClicked()
{
    iCostType = CostRecOther;
    enableNonElectricityFields();
}

//---------------------------------------------------------------------------------------
//
//  on_rbPeriodic_clicked
//
//---------------------------------------------------------------------------------------
void DataInputDialog::slotPeriodicClicked()
{
    iCostType = CostRecPeriodic;
    enableNonElectricityFields();
}

//---------------------------------------------------------------------------------------
//
//  on_rbPublicLoadSession_toggled
//
//  Handle the switch between a non-public and public load session
//
//---------------------------------------------------------------------------------------
void DataInputDialog::slotPublicLoadSessionToggled(bool checked)
{
    if (checked)
    {
        bPublicLoadSession = true;
        tiStartTime = QTime::fromString("00:00", "HH:mm");
        enableElectricityFieldsPublic();
        emit signLoadElectricityDefaults();

        //        setElectricityDefaultNonPublic();
    }
    else
    {
        bPublicLoadSession = false;
    }
}

//---------------------------------------------------------------------------------------
//
//  Retrieve time set by user
//
//---------------------------------------------------------------------------------------
void DataInputDialog::slotStartTimeChanged(const QTime &time)
{
    //-----------------------------------------------------------------------------------
    //
    //  Only retrieve time when cost type is electricity otherwise ignore or discard
    //
    if (iCostType == 2)
    {
        bFirstLoadPeriodChanged = true;
        getStartTime();
        calcNonPublicLoadPerSession(0);
        calcCostNonPublicElectricity();
    }
}

//---------------------------------------------------------------------------------------
//
//  loadElectricityDefaults
//
//  Slot: show the default default values of the electricity input:
//      - default start time of load session
//      - default max KWh
//      - default end load session accu percentage
//
//---------------------------------------------------------------------------------------
void DataInputDialog::loadElectricityDefaults()
{
    ui->lnDescription->setText("Laden");
    ui->teStartTime->setDisplayFormat(strStartTimeFormat);
    ui->teStartTime->setTime(QTime::fromString("00:00"));
    ui->lnKWhMax->setText(QString::number(ApplicationConfiguration->getDKWhDef(),'f', 1));
    ui->lnAccuPercentageEnd->setText(QString::number(
                            ApplicationConfiguration->getIAccuDefEndPercentage()));

    //-----------------------------------------------------------------------------------
    //
    //  Create tablemodel
    //
    ElectricityCostModel->loadDataDefault();

}

//---------------------------------------------------------------------------------------
//
//  resetDialog
//  Reset the dialog to the default again
//
//---------------------------------------------------------------------------------------
void DataInputDialog::resetDialog()
{

    ui->deRecordDate->setDate(QDate::currentDate());

    ui->lnDescription->clear();
    strDescription = "";

    ui->lnAmount->clear();
    dAmount = 0.0;          // Amount of the record

    ui->teStartTime->clear();
    iStartHour = 0;
    iStartMinute = 0;

    dDefaultKWh = ApplicationConfiguration->getDKWhDef();
    dTotalKWh = 0.0;        // total amount of KWh loaded during load session
    iAccuEndPercentage = ApplicationConfiguration->getIAccuDefEndPercentage();
    iAccuStartPercentage = 0;
    iCostType = 0;
    iMillage = 0;
    strDate = "";
    strStartTime = "";
    bFirstLoadPeriodChanged = false;
    bPublicLoadSession = false;
    bStartLoadTimeChanged = false;

    bClosePressed = false;
    ui->lnDescription->setFocus();
}

//---------------------------------------------------------------------------------------
//
//  retrieveData
//
//  Retrieve input data from dialog
//  Except the electricity data
//
//---------------------------------------------------------------------------------------
void DataInputDialog::retrieveData()
{

    //-----------------------------------------------------------------------------------
    //
    //  Retrieve data
    //
    daRecordDate = ui->deRecordDate->date();
    strDescription = ui->lnDescription->text();
    dAmount = ui->lnAmount->text().toFloat();
}

//---------------------------------------------------------------------------------------
//
//  showStatus
//
//  Show messages in the status bar of the input dialog
//
//---------------------------------------------------------------------------------------
void DataInputDialog::showStatus(const QString &message, int timeoutMs)
{
    DataInputDialogStatusBar->showMessage(message, timeoutMs);
}

//---------------------------------------------------------------------------------------
//
//  storeData
//
//  Store the data to the database
//
//---------------------------------------------------------------------------------------
void DataInputDialog::storeData()
{
    //-----------------------------------------------------------------------------------
    //
    //  Create and fill DataInputModel instance with the acAutoCost data
    //
    dbData = new DataInputModel();
    dbData->setIRecordType(iCostType);
    dbData->setQdRecordDate(daRecordDate);
    dbData->setStrRecordDescription(strDescription);
    dbData->setDRecordAmount(dAmount);
    dbData->setIRecordFrequency(0);

    //-----------------------------------------------------------------------------------
    //
    //  Add acElectricity data if a load session record
    //
    if (iCostType == CostRecElectricity)
    {
        dbData->setIRecordKMTotal(iMillage);
        dbData->setDRecordKWhLoaded(dTotalKWh);
        dbData->setIRecordCapBatteryStart(iAccuStartPercentage);
        dbData->setIRecordCapBatteryEnd(iAccuEndPercentage);
        dbData->setQtRecordTime(tiStartTime);
    }

    //-----------------------------------------------------------------------------------
    //
    //  Store data into database
    //
    if (dbData->dataToDatabase() == 0)
    {
        qDebug() << "AutoCost record store succesfull";
    }
    else
    {
        qDebug() << "AutoCost record store failed";
    }

    //-----------------------------------------------------------------------------------
    //
    //  Cleanup for next call
    //
    delete dbData;

}
