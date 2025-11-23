
// ========== Includes ==========
#include "wx/wx.h"                          // wxWidgets Haupt-Header
#include "SPR_GUI.h"                        // Unsere GUI-Klasse
#include "ModbusIOException.h"  // Für Exception-Behandlung


class SPR_App : public wxApp
{
public:

    bool OnInit() override
    {
        try
        {
            SPR_GUI* frame = new SPR_GUI();

            // Zeige das Fenster an (macht es sichtbar)
            frame->Show(true);

            // Rückgabe true = Erfolg, Anwendung läuft weiter
            return true;
        }

        catch (Modbus::Exception err)
        {
            // Falls beim Erstellen der GUI ein Fehler auftritt
            // (sollte normalerweise nicht passieren, da noch keine
            // Verbindung aufgebaut wird)

            switch (err)
            {
            case Modbus::Exception::ConnectError:
                wxMessageBox(
                    wxT("Fehler beim Initialisieren der Modbus-Bibliothek!\n")
                    wxT("Pruefen Sie ob die libmodbus korrekt installiert ist."),
                    wxT("Initialisierungsfehler"),
                    wxOK | wxICON_ERROR
                );
                break;


            default:
                wxMessageBox(
                    wxT("Unbekannter Fehler beim Starten der Anwendung."),
                    wxT("Fehler"),
                    wxOK | wxICON_ERROR
                );
                break;
            }

            // Rückgabe false = Fehler, Anwendung wird beendet
            return false;
        }
        catch (...)
        {
            // Fange alle anderen Exceptions ab
            wxMessageBox(
                wxT("Kritischer Fehler beim Starten!\n")
                wxT("Bitte pruefen Sie die Installation."),
                wxT("Kritischer Fehler"),
                wxOK | wxICON_ERROR
            );
            return false;
        }
    }

    int OnExit() override
    {


        return 0;  // Erfolgreicher Exit
    }
};

wxIMPLEMENT_APP(SPR_App);