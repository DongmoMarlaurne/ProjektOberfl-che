

#include "SPR_GUI.h"
#include "ModbusIOException.h"  // Für Exception-Handling


SPR_GUI::SPR_GUI()

    : TestingUIBase(nullptr),  // Ruft Basis-Konstruktor auf (kein Parent)

    io(nullptr),              // Noch keine Verbindung

    isConnected(false)        // Status: nicht verbunden

{
    // Erstelle die zusätzlichen Tabs für Analog I/O
    CreateAnalogOutputTab();
    CreateAnalogInputTab();

    // Erstelle Timer für zyklisches Auslesen (100ms = 10Hz)
    updateTimer = new wxTimer(this);

    // Verbinde Timer-Event mit Handler-Funktion
    // Immer wenn der Timer abläuft, wird OnUpdateTimer aufgerufen
    Bind(wxEVT_TIMER, &SPR_GUI::OnUpdateTimer, this);

    // Alle Bedienelemente initial deaktivieren (erst nach Connect aktivieren)
    EnableInputElements(false);
}

SPR_GUI::~SPR_GUI()
{
    // Timer stoppen falls er noch läuft
    if (updateTimer->IsRunning())
        updateTimer->Stop();

    // Timer-Objekt löschen
    delete updateTimer;

    // Modbus-Verbindung trennen und Objekt löschen
    if (io != nullptr)
        delete io;
}

void SPR_GUI::io_connect(wxCommandEvent& event)
{

    // Fall 1: Bereits verbunden -> Trennen
    if (isConnected)
    {
        // Timer stoppen (keine Updates mehr)
        updateTimer->Stop();

        // Modbus-Objekt löschen (Verbindung wird automatisch getrennt)
        delete io;
        io = nullptr;

        // Status aktualisieren
        isConnected = false;

        // Button-Text ändern
        bt_connect->SetLabel(wxT("Verbinden"));

        // Alle Bedienelemente deaktivieren
        EnableInputElements(false);

        // Bestätigung anzeigen
        wxMessageBox(wxT("Verbindung getrennt"), wxT("Info"),
            wxOK | wxICON_INFORMATION);
        return;
    }


    try
    {
        // IP-Adresse aus Eingabefeld auslesen
        wxString ipStr = input_ip->GetValue();

        // Neues Modbus-Objekt erstellen (baut Verbindung auf)
        // mb_str() konvertiert wxString zu const char*
        io = new modio(ipStr.mb_str());

        // Wenn wir hier ankommen war die Verbindung erfolgreich
        isConnected = true;

        // Button-Text ändern
        bt_connect->SetLabel(wxT("Trennen"));

        // Alle Bedienelemente aktivieren
        EnableInputElements(true);

        // Timer starten: alle 100 Millisekunden OnUpdateTimer aufrufen
        updateTimer->Start(100);

        // Erfolgsbestätigung
        wxMessageBox(wxT("Erfolgreich verbunden mit ") + ipStr,
            wxT("Verbindung OK"),
            wxOK | wxICON_INFORMATION);
    }

    catch (Modbus::Exception err)
    {
        // Fehlerbehandlung: Verbindung fehlgeschlagen
        switch (err)
        {
        case Modbus::Exception::ConnectError:
            // Spezifischer Fehler: Kann nicht verbinden
            wxMessageBox(wxT("Kann keine Verbindung aufbauen!\n")
                wxT("Pruefen Sie:\n")
                wxT("- IP-Adresse korrekt?\n")
                wxT("- WAGO eingeschaltet?\n")
                wxT("- Netzwerkkabel verbunden?\n")
                wxT("- Beide im gleichen Netz (192.168.1.x)?"),
                wxT("Verbindungsfehler"),
                wxOK | wxICON_ERROR);
            break;
        default:

            // Unbekannter Fehler
            wxMessageBox(wxT("Unbekannter Fehler beim Verbinden"),
                wxT("Fehler"),
                wxOK | wxICON_ERROR);
            break;
        }

        isConnected = false;
    }

}

void SPR_GUI::set_out(int address, wxCommandEvent& event)

{
    // Prüfen ob überhaupt verbunden
    if (!isConnected)
        return;

    try
    {
        // Hole die Checkbox die das Event ausgelöst hat
        wxCheckBox* checkbox = static_cast<wxCheckBox*>(event.GetEventObject());

        // Prüfe ob Checkbox aktiviert oder deaktiviert wurde
        if (checkbox->IsChecked())
        {
            // Aktiviert -> Bit auf 1 setzen
            io->SetBit(DO_START_ADDR + address);
        }
        else
        {
            // Deaktiviert -> Bit auf 0 setzen
            io->DelBit(DO_START_ADDR + address);
        }
    }

    catch (Modbus::Exception err)
    {
        // Fehler beim Schreiben
        wxMessageBox(wxT("Fehler beim Setzen des Ausgangs"),
            wxT("I/O Fehler"),
            wxOK | wxICON_ERROR);
    }
}

void SPR_GUI::toggle_o1(wxCommandEvent& event) { set_out(0, event); }
void SPR_GUI::toggle_o2(wxCommandEvent& event) { set_out(1, event); }
void SPR_GUI::toggle_o3(wxCommandEvent& event) { set_out(2, event); }
void SPR_GUI::toggle_o4(wxCommandEvent& event) { set_out(3, event); }
void SPR_GUI::toggle_o5(wxCommandEvent& event) { set_out(4, event); }
void SPR_GUI::toggle_o6(wxCommandEvent& event) { set_out(5, event); }
void SPR_GUI::toggle_o7(wxCommandEvent& event) { set_out(6, event); }
void SPR_GUI::toggle_o8(wxCommandEvent& event) { set_out(7, event); }

void SPR_GUI::OnUpdateTimer(wxTimerEvent& event)
{

    // Nur ausführen wenn verbunden
    if (!isConnected)
        return;

    try
    {
        // Lese alle digitalen Eingänge (DI1-DI8)
        UpdateDigitalInputs();

        // Lese alle analogen Eingänge (AI1-AI4)
        UpdateAnalogInputs();
    }
    catch (Modbus::Exception err)
    {
        // Bei Kommunikationsfehler: Verbindung verloren
        updateTimer->Stop();
        isConnected = false;
        EnableInputElements(false);

        wxMessageBox(wxT("Verbindung zur Hardware verloren!\n")
            wxT("Bitte neu verbinden."),
            wxT("Kommunikationsfehler"),
            wxOK | wxICON_ERROR);
    }

}

void SPR_GUI::UpdateDigitalInputs()
{

    // Lese jeden Eingang einzeln und setze Checkbox-Status
    // GetBit() gibt true/false zurück, SetValue() setzt Checkbox
    in_1->SetValue(io->GetBit(DI_START_ADDR + 0));
    in_2->SetValue(io->GetBit(DI_START_ADDR + 1));
    in_3->SetValue(io->GetBit(DI_START_ADDR + 2));
    in_4->SetValue(io->GetBit(DI_START_ADDR + 3));
    in_5->SetValue(io->GetBit(DI_START_ADDR + 4));
    in_6->SetValue(io->GetBit(DI_START_ADDR + 5));
    in_7->SetValue(io->GetBit(DI_START_ADDR + 6));
    in_8->SetValue(io->GetBit(DI_START_ADDR + 7));

    // Checkboxen deaktivieren (nur Anzeige, nicht klickbar)
    in_1->Enable(false);
    in_2->Enable(false);
    in_3->Enable(false);
    in_4->Enable(false);
    in_5->Enable(false);
    in_6->Enable(false);
    in_7->Enable(false);
    in_8->Enable(false);

}

void SPR_GUI::UpdateAnalogInputs()
{
    // Lese jeden analogen Eingang (Rückgabe: Spannung in Volt)
    float ai1 = io->ReadAnalog(AI_START_ADDR + 0);
    float ai2 = io->ReadAnalog(AI_START_ADDR + 1);
    float ai3 = io->ReadAnalog(AI_START_ADDR + 2);
    float ai4 = io->ReadAnalog(AI_START_ADDR + 3);

    // Formatiere Werte als String (3 Nachkommastellen) und zeige an
    // Format: "X.XXX V"
    ai1_value->SetLabel(wxString::Format(wxT("%.3f V"), ai1));
    ai2_value->SetLabel(wxString::Format(wxT("%.3f V"), ai2));
    ai3_value->SetLabel(wxString::Format(wxT("%.3f V"), ai3));
    ai4_value->SetLabel(wxString::Format(wxT("%.3f V"), ai4));
}

void SPR_GUI::CreateAnalogOutputTab()
{

    // Neues Panel für den Tab erstellen
    m_panel_ao = new wxPanel(tabview, wxID_ANY);

    // Vertikaler Layout-Manager (Zeilen untereinander)
    wxBoxSizer* layout_ao = new wxBoxSizer(wxVERTICAL);

    // ========== Zeile für AO1 ==========
    wxBoxSizer* ao1_sizer = new wxBoxSizer(wxHORIZONTAL);

    // Label "AO1:"
    wxStaticText* ao1_label = new wxStaticText(m_panel_ao, wxID_ANY, wxT("AO1:"));
    ao1_sizer->Add(ao1_label, 0, wxALL | wxALIGN_CENTER_VERTICAL, 5);

    // Eingabefeld für Spannungswert
    ao1_input = new wxTextCtrl(m_panel_ao, wxID_ANY, wxT("0.0"),
        wxDefaultPosition, wxSize(100, -1));
    ao1_sizer->Add(ao1_input, 0, wxALL, 5);

    // Button "Setzen"
    ao1_set_btn = new wxButton(m_panel_ao, wxID_ANY, wxT("Setzen"));
    // Event-Handler verbinden: Wenn Button geklickt -> OnSetAO1 aufrufen
    ao1_set_btn->Bind(wxEVT_BUTTON, &SPR_GUI::OnSetAO1, this);
    ao1_sizer->Add(ao1_set_btn, 0, wxALL, 5);

    // Info-Text über gültigen Bereich
    wxStaticText* ao1_unit = new wxStaticText(m_panel_ao, wxID_ANY,
        wxT("V (-10 bis +10)"));
    ao1_sizer->Add(ao1_unit, 0, wxALL | wxALIGN_CENTER_VERTICAL, 5);
    // ========== Zeile für AO2 ==========
    wxBoxSizer* ao2_sizer = new wxBoxSizer(wxHORIZONTAL);

    wxStaticText* ao2_label = new wxStaticText(m_panel_ao, wxID_ANY, wxT("AO2:"));
    ao2_sizer->Add(ao2_label, 0, wxALL | wxALIGN_CENTER_VERTICAL, 5);

    ao2_input = new wxTextCtrl(m_panel_ao, wxID_ANY, wxT("0.0"),
        wxDefaultPosition, wxSize(100, -1));
    ao2_sizer->Add(ao2_input, 0, wxALL, 5);

    ao2_set_btn = new wxButton(m_panel_ao, wxID_ANY, wxT("Setzen"));
    ao2_set_btn->Bind(wxEVT_BUTTON, &SPR_GUI::OnSetAO2, this);
    ao2_sizer->Add(ao2_set_btn, 0, wxALL, 5);

    wxStaticText* ao2_unit = new wxStaticText(m_panel_ao, wxID_ANY,
        wxT("V (-10 bis +10)"));
    ao2_sizer->Add(ao2_unit, 0, wxALL | wxALIGN_CENTER_VERTICAL, 5);

    // Beide Zeilen zum Layout hinzufügen
    layout_ao->Add(ao1_sizer, 0, wxEXPAND | wxALL, 10);
    layout_ao->Add(ao2_sizer, 0, wxEXPAND | wxALL, 10);

    // Layout dem Panel zuweisen
    m_panel_ao->SetSizer(layout_ao);

    // Tab zum Notebook hinzufügen
    tabview->AddPage(m_panel_ao, wxT("AO"), false);

}

void SPR_GUI::OnSetAO1(wxCommandEvent& event)

{

    // Nur ausführen wenn verbunden
    if (!isConnected)
        return;

    try
    {
        // Eingabewert als String auslesen
        wxString valueStr = ao1_input->GetValue();

        // String zu Double konvertieren
        double value;
        if (!valueStr.ToDouble(&value))
        {

            // Konvertierung fehlgeschlagen -> ungültige Eingabe
            wxMessageBox(wxT("Ungueltige Eingabe!\n")
                wxT("Bitte Zahl zwischen -10 und 10 eingeben.\n")
                wxT("Beispiel: 5.5 oder -3.2"),
                wxT("Fehler"),
                wxOK | wxICON_ERROR);
            return;
        }

        if (value < -10.0 || value > 10.0)

        {

            wxMessageBox(wxT("Wert muss zwischen -10V und +10V liegen!"),
                wxT("Fehler"),
                wxOK | wxICON_ERROR);
            return;
        }

        // Wert an Hardware schreiben (Double -> Float Cast)
        io->WriteAnalog(AO_START_ADDR + 0, static_cast<float>(value));

        // Erfolgsbestätigung
        wxMessageBox(wxString::Format(wxT("AO1 auf %.3f V gesetzt"), value),
            wxT("Erfolg"),
            wxOK | wxICON_INFORMATION);

    }

    catch (Modbus::Exception err)

    {
        // Fehler beim Schreiben
        wxMessageBox(wxT("Fehler beim Setzen von AO1"),
            wxT("I/O Fehler"),
            wxOK | wxICON_ERROR);

    }
}

void SPR_GUI::OnSetAO2(wxCommandEvent& event)
{
    if (!isConnected)
        return;




    try
    {
        wxString valueStr = ao2_input->GetValue();
        double value;

        if (!valueStr.ToDouble(&value))
        {
            wxMessageBox(wxT("Ungueltige Eingabe!\n")
                wxT("Bitte Zahl zwischen -10 und 10 eingeben.\n")
                wxT("Beispiel: 5.5 oder -3.2"),
                wxT("Fehler"),
                wxOK | wxICON_ERROR);

            return;
        }

        if (value < -10.0 || value > 10.0)
        {
            wxMessageBox(wxT("Wert muss zwischen -10V und +10V liegen!"),
                wxT("Fehler"),
                wxOK | wxICON_ERROR);

            return;
        }

        io->WriteAnalog(AO_START_ADDR + 1, static_cast<float>(value));

        wxMessageBox(wxString::Format(wxT("AO2 auf %.3f V gesetzt"), value),
            wxT("Erfolg"),
            wxOK | wxICON_INFORMATION);
    }
    catch (Modbus::Exception err)

    {
        wxMessageBox(wxT("Fehler beim Setzen von AO2"),
            wxT("I/O Fehler"),
            wxOK | wxICON_ERROR);
    }
}

void SPR_GUI::CreateAnalogInputTab()
{

    // Neues Panel erstellen
    m_panel_ai = new wxPanel(tabview, wxID_ANY);
    wxBoxSizer* layout_ai = new wxBoxSizer(wxVERTICAL);

    // ========== Zeile für AI1 ==========
    wxBoxSizer* ai1_sizer = new wxBoxSizer(wxHORIZONTAL);
    ai1_sizer->Add(new wxStaticText(m_panel_ai, wxID_ANY, wxT("AI1:")), 0,
        wxALL | wxALIGN_CENTER_VERTICAL, 5);
    // Wertanzeige (wird später vom Timer aktualisiert)
    ai1_value = new wxStaticText(m_panel_ai, wxID_ANY, wxT("0.000 V"),
        wxDefaultPosition, wxSize(100, -1));
    ai1_sizer->Add(ai1_value, 0, wxALL | wxALIGN_CENTER_VERTICAL, 5);

    // ========== Zeile für AI2 ==========
    wxBoxSizer* ai2_sizer = new wxBoxSizer(wxHORIZONTAL);
    ai2_sizer->Add(new wxStaticText(m_panel_ai, wxID_ANY, wxT("AI2:")), 0,
        wxALL | wxALIGN_CENTER_VERTICAL, 5);
    ai2_value = new wxStaticText(m_panel_ai, wxID_ANY, wxT("0.000 V"),
        wxDefaultPosition, wxSize(100, -1));
    ai2_sizer->Add(ai2_value, 0, wxALL | wxALIGN_CENTER_VERTICAL, 5);

    // ========== Zeile für AI3 ==========
    wxBoxSizer* ai3_sizer = new wxBoxSizer(wxHORIZONTAL);
    ai3_sizer->Add(new wxStaticText(m_panel_ai, wxID_ANY, wxT("AI3:")), 0,
        wxALL | wxALIGN_CENTER_VERTICAL, 5);
    ai3_value = new wxStaticText(m_panel_ai, wxID_ANY, wxT("0.000 V"),
        wxDefaultPosition, wxSize(100, -1));
    ai3_sizer->Add(ai3_value, 0, wxALL | wxALIGN_CENTER_VERTICAL, 5);

    // ========== Zeile für AI4 ==========
    wxBoxSizer* ai4_sizer = new wxBoxSizer(wxHORIZONTAL);
    ai4_sizer->Add(new wxStaticText(m_panel_ai, wxID_ANY, wxT("AI4:")), 0,
        wxALL | wxALIGN_CENTER_VERTICAL, 5);
    ai4_value = new wxStaticText(m_panel_ai, wxID_ANY, wxT("0.000 V"),
        wxDefaultPosition, wxSize(100, -1));
    ai4_sizer->Add(ai4_value, 0, wxALL | wxALIGN_CENTER_VERTICAL, 5);

    // Alle Zeilen hinzufügen
    layout_ai->Add(ai1_sizer, 0, wxEXPAND | wxALL, 10);
    layout_ai->Add(ai2_sizer, 0, wxEXPAND | wxALL, 10);
    layout_ai->Add(ai3_sizer, 0, wxEXPAND | wxALL, 10);
    layout_ai->Add(ai4_sizer, 0, wxEXPAND | wxALL, 10);

    // Layout zuweisen und Tab hinzufügen
    m_panel_ai->SetSizer(layout_ai);
    tabview->AddPage(m_panel_ai, wxT("AI"), false);

}

void SPR_GUI::EnableInputElements(bool enable)
{
    // Digitale Ausgänge (DO1-DO8)
    out_1->Enable(enable);
    out_2->Enable(enable);
    out_3->Enable(enable);
    out_4->Enable(enable);
    out_5->Enable(enable);
    out_6->Enable(enable);
    out_7->Enable(enable);
    out_8->Enable(enable);

    // Analoge Ausgänge (AO1-AO2)
    // Prüfung auf nullptr falls Tabs noch nicht erstellt
    if (ao1_input) ao1_input->Enable(enable);
    if (ao2_input) ao2_input->Enable(enable);
    if (ao1_set_btn) ao1_set_btn->Enable(enable);
    if (ao2_set_btn) ao2_set_btn->Enable(enable);
}