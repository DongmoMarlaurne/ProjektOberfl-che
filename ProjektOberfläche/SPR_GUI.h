
#ifndef SPR_GUI_H
#define SPR_GUI_H

// ========== Includes ==========
#include <wx/wx.h>              // Haupt-wxWidgets Header
#include "TestingUI.h"          // Basis-UI Klasse (von wxFormBuilder generiert)
#include <modio.h>  // WAGO Modbus Kommunikation

#pragma once
using namespace std;


class SPR_GUI : public TestingUIBase
{
private:
    // ========== Modbus Kommunikation ==========
    modio* io;                  ///< Zeiger auf Modbus IO-Objekt (NULL wenn nicht verbunden)
    wxTimer* updateTimer;       ///< Timer für zyklisches Auslesen der Eingänge
    bool isConnected;           ///< Verbindungsstatus zur Hardware

    // ========== UI-Komponenten für Analoge Ausgänge ==========
    wxPanel* m_panel_ao;        ///< Panel für Analoge Ausgänge Tab
    wxTextCtrl* ao1_input;      ///< Eingabefeld für AO1 Spannungswert
    wxTextCtrl* ao2_input;      ///< Eingabefeld für AO2 Spannungswert
    wxButton* ao1_set_btn;      ///< Button zum Setzen von AO1
    wxButton* ao2_set_btn;      ///< Button zum Setzen von AO2

    // ========== UI-Komponenten für Analoge Eingänge ==========
    wxPanel* m_panel_ai;        ///< Panel für Analoge Eingänge Tab
    wxStaticText* ai1_value;    ///< Textfeld zur Anzeige von AI1 (in Volt)
    wxStaticText* ai2_value;    ///< Textfeld zur Anzeige von AI2 (in Volt)
    wxStaticText* ai3_value;    ///< Textfeld zur Anzeige von AI3 (in Volt)
    wxStaticText* ai4_value;    ///< Textfeld zur Anzeige von AI4 (in Volt)
    // ========== WAGO Modbus Adressen ==========
        // WICHTIG: Diese Adressen müssen an Ihre WAGO-Konfiguration angepasst werden!
        // Die Adressen finden Sie im WAGO Web-Based-Management unter "I/O Mapping"
    static const int DO_START_ADDR = 0;      ///< Startadresse Digitale Ausgänge (Bits 0-7)
    static const int DI_START_ADDR = 0;      ///< Startadresse Digitale Eingänge (Bits 0-7)
    static const int AO_START_ADDR = 512;    ///< Startadresse Analoge Ausgänge (Register)
    static const int AI_START_ADDR = 512;    ///< Startadresse Analoge Eingänge (Register)

public:

    SPR_GUI();


    ~SPR_GUI();


    void io_connect(wxCommandEvent& event) override;

    // ========== Digitale Ausgänge ==========

    void set_out(int address, wxCommandEvent& event);

    // Override-Funktionen für die 8 digitalen Ausgänge
    void toggle_o1(wxCommandEvent& event) override;
    void toggle_o2(wxCommandEvent& event) override;
    void toggle_o3(wxCommandEvent& event) override;
    void toggle_o4(wxCommandEvent& event) override;
    void toggle_o5(wxCommandEvent& event) override;
    void toggle_o6(wxCommandEvent& event) override;
    void toggle_o7(wxCommandEvent& event) override;
    void toggle_o8(wxCommandEvent& event) override;

    // ========== Timer und Update-Funktionen ==========

    void OnUpdateTimer(wxTimerEvent& event);

    void UpdateDigitalInputs();

    void UpdateAnalogInputs();

    // ========== Analoge Ausgänge ==========

    void CreateAnalogOutputTab();


    void OnSetAO1(wxCommandEvent& event);

    void OnSetAO2(wxCommandEvent& event);

    // ========== Analoge Eingänge ==========

    void CreateAnalogInputTab();

    // ========== Hilfsfunktionen ==========

    void EnableInputElements(bool enable);




};



#endif // SPR_GUI_H