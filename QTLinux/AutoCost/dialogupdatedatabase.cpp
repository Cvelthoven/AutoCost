//---------------------------------------------------------------------------------------
//
//  Module: dialogupdatedatabase.cpp
//
//  Class DialogUpdateDatabase controls the dialog to update the database
//  The dialog let the user select the *.csv file with electricity data that must be
//  loaded. Returns information about the data in the *.csv file and gives the
//  user the option to actual store the data into the database.
//
//  Reading the *.csv file is done with the claas ReadCsvElectricityFile.
//  Storing the data found is done with the class ReadCsvElectricityFile
//
//---------------------------------------------------------------------------------------
//
//  Header files
//
//---------------------------------------------------------------------------------------
#include "dialogupdatedatabase.h"
#include "ui_dialogupdatedatabase.h"

//---------------------------------------------------------------------------------------
//
//  Not already defined in dialogupdatedatabase.h
//
#include <QFileDialog>

#include <QDebug>

//---------------------------------------------------------------------------------------
//
//  Class DialogUpdateDatabase constructors and destructors
//
//---------------------------------------------------------------------------------------
DialogUpdateDatabase::DialogUpdateDatabase(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::DialogUpdateDatabase)
{
    //-----------------------------------------------------------------------------------
    //
    //  Setup dialog
    //
    ui->setupUi(this);
    ui->btDbLoadRecords->setEnabled(false);
    ui->btReadInputFile->setEnabled(false);

    connect(ui->btDbLoadRecords, &QPushButton::clicked,
            this, &DialogUpdateDatabase::slotbtDbLoadRecords_clicked);
    connect(ui->btReadInputFile, &QPushButton::clicked,
            this, &DialogUpdateDatabase::slotbtReadInputFile_clicked);
    connect(ui->buttonBox, &QDialogButtonBox::clicked,
            this, &DialogUpdateDatabase::slotbuttonBox_accepted);
    connect(ui->buttonBox, &QDialogButtonBox::clicked,
            this, &DialogUpdateDatabase::slotbuttonBox_rejected);
    connect(ui->lneFileName, &QLineEdit::editingFinished,
            this, &DialogUpdateDatabase::slotlneFileName_editingFinished);
    connect(ui->btFileNameBrowse, &QPushButton::clicked,
            this, &DialogUpdateDatabase::slotbtFileNameBrowse_clicked);


    //-----------------------------------------------------------------------------------
    //
    //  Execute dialog
    //
    DialogUpdateDatabase::exec();
}

DialogUpdateDatabase::~DialogUpdateDatabase()
{
    delete ui;
    delete reElectricityFileData;
}

//---------------------------------------------------------------------------------------
//
//  Class DialogUpdateDatabase methods
//
//---------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------
//
//  slotbtDbLoadRecords_clicked
//
//---------------------------------------------------------------------------------------
void DialogUpdateDatabase::slotbtDbLoadRecords_clicked()
{
    if (reElectricityFileData->DataToDatabase() == 0)
    {
        qDebug() << "Data load succesfull ";
    }
    else
    {
        qDebug() << "Data load failed ";
    }
}

//---------------------------------------------------------------------------------------
//
//  slotbtFileNameBrowse_clicked
//
//  Allows the user to select a file from the filesystem
//
//---------------------------------------------------------------------------------------
void DialogUpdateDatabase::slotbtFileNameBrowse_clicked()
{
    strCsvFileName = QFileDialog::getOpenFileName(this,
                                                    tr("Open electricity data file"),
                                                    QString(),
                                                    tr("All files (*)"));
    if (strCsvFileName.length() != 0)
    {
        ui->lneFileName->setText(strCsvFileName);
        ui->btReadInputFile->setEnabled(true);
    }
    else
    {
        ui->lneFileName->setText("");

    }

}

//---------------------------------------------------------------------------------------
//
//  slotbtReadInputFile_clicked
//
//  Reads the selected file and shows fileinformation in the dialog
//  Uses ReadCsvElectricityFile
//
//---------------------------------------------------------------------------------------
void DialogUpdateDatabase::slotbtReadInputFile_clicked()
{
    if (strCsvFileName.length() != 0)
    {
        reElectricityFileData = new ReadCsvElectricityFile();
        if (reElectricityFileData->ReadFile(&strCsvFileName) == 0)
        {
            ui->lneRecordNumber->setText(
                QString::number(reElectricityFileData->getILineTotal()));
            ui->lneRecordFirst->setText(
                reElectricityFileData->getQdFirstRecordDate().toString("dd-MMM-yyyy"));
            ui->lneRecordLast->setText(
                reElectricityFileData->getQdLastRecordDate().toString("dd-MMM-yyyy"));
            if (reElectricityFileData->getILineTotal() > 0)
            {
                ui->btDbLoadRecords->setEnabled(true);
            }
        }
        else
        {
            qDebug() << "Reading " << strCsvFileName << " failed";
        }
    }
}

//---------------------------------------------------------------------------------------
//
//  slotbuttonBox_accepted
//
//---------------------------------------------------------------------------------------
void DialogUpdateDatabase::slotbuttonBox_accepted()
{

}

//---------------------------------------------------------------------------------------
//
//  slotbuttonBox_rejected
//
//---------------------------------------------------------------------------------------
void DialogUpdateDatabase::slotbuttonBox_rejected()
{

}

//---------------------------------------------------------------------------------------
//
//  slotlneFileName_editingFinished
//
//---------------------------------------------------------------------------------------
void DialogUpdateDatabase::slotlneFileName_editingFinished()
{

}
