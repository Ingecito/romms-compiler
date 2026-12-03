#include <gtkmm.h>
#include "parser.hpp"
#include <fstream>
#include <sstream>
#include <string>
#include "lexer.hpp"

static bool tiene_extension_rms(const std::string& ruta) {
    const std::string sufijo = ".rms";
    if (ruta.size() < sufijo.size()) {
        return false;
    }
    return ruta.compare(ruta.size() - sufijo.size(), sufijo.size(), sufijo) == 0;
}

class RommsVentana : public Gtk::Window {
public:
    RommsVentana()
        : box_principal_(Gtk::Orientation::VERTICAL, 8),
          box_botones_(Gtk::Orientation::HORIZONTAL, 8),
          grid_paneles_(),
          btn_limpiar_("Limpiar"),
          btn_abrir_("Abrir"),
          btn_guardar_("Guardar"),
          btn_salir_("Salir"),
          btn_analizar_("Analizar"),
          lbl_codigo_("Código (*.rms)"),
          lbl_tokens_("Tokens"),
          lbl_sintaxis_("Sintaxis"),
          lbl_errores_("Errores") {
        set_title("Romms Compiler (rommsc) - Interfaz");
        set_default_size(1100, 720);

        box_principal_.set_margin(10);
        set_child(box_principal_);

        // Barra de botones
        box_botones_.append(btn_limpiar_);
        box_botones_.append(btn_abrir_);
        box_botones_.append(btn_guardar_);
        box_botones_.append(btn_analizar_);
        box_botones_.append(btn_salir_);
        box_principal_.append(box_botones_);

        // Configuración de áreas de texto
        configurar_vista(txt_codigo_, scroll_codigo_, true);
        configurar_vista(txt_tokens_, scroll_tokens_, false);
        configurar_vista(txt_sintaxis_, scroll_sintaxis_, false);
        configurar_vista(txt_errores_, scroll_errores_, false);

        txt_sintaxis_->get_buffer()->set_text(
            "Listo para análisis sintáctico.\n"
            "Abre o escribe código *.rms y presiona Analizar."
        );

        grid_paneles_.set_row_homogeneous(true);
        grid_paneles_.set_column_homogeneous(true);
        grid_paneles_.set_row_spacing(8);
        grid_paneles_.set_column_spacing(8);
        grid_paneles_.set_expand(true);

        agregar_panel(lbl_codigo_, scroll_codigo_, 0, 0);
        agregar_panel(lbl_tokens_, scroll_tokens_, 0, 1);
        agregar_panel(lbl_sintaxis_, scroll_sintaxis_, 1, 0);
        agregar_panel(lbl_errores_, scroll_errores_, 1, 1);

        box_principal_.append(grid_paneles_);

        // Conexión de señales
        btn_limpiar_.signal_clicked().connect(sigc::mem_fun(*this, &RommsVentana::on_limpiar));
        btn_abrir_.signal_clicked().connect(sigc::mem_fun(*this, &RommsVentana::on_abrir));
        btn_guardar_.signal_clicked().connect(sigc::mem_fun(*this, &RommsVentana::on_guardar));
        btn_analizar_.signal_clicked().connect(sigc::mem_fun(*this, &RommsVentana::on_analizar));
        btn_salir_.signal_clicked().connect([this]() { close(); });
    }

private:
    Gtk::Box box_principal_;
    Gtk::Box box_botones_;
    Gtk::Grid grid_paneles_;

    Gtk::Button btn_limpiar_, btn_abrir_, btn_guardar_, btn_salir_, btn_analizar_;
    Gtk::Label lbl_codigo_, lbl_tokens_, lbl_sintaxis_, lbl_errores_;

    Gtk::TextView* txt_codigo_ = nullptr;
    Gtk::TextView* txt_tokens_ = nullptr;
    Gtk::TextView* txt_sintaxis_ = nullptr;
    Gtk::TextView* txt_errores_ = nullptr;

    Gtk::ScrolledWindow scroll_codigo_, scroll_tokens_, scroll_sintaxis_, scroll_errores_;
    std::string ruta_actual_;

    void configurar_vista(Gtk::TextView*& vista, Gtk::ScrolledWindow& scroll, bool editable) {
        vista = Gtk::make_managed<Gtk::TextView>();
        vista->set_editable(editable);
        vista->set_monospace(true);
        vista->set_wrap_mode(Gtk::WrapMode::WORD_CHAR);

        scroll.set_child(*vista);
        scroll.set_policy(Gtk::PolicyType::AUTOMATIC, Gtk::PolicyType::AUTOMATIC);
        scroll.set_expand(true);
    }

    void agregar_panel(Gtk::Label& etiqueta, Gtk::ScrolledWindow& scroll, int fila, int col) {
        auto* caja = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::VERTICAL, 4);
        etiqueta.set_halign(Gtk::Align::START);
        caja->append(etiqueta);
        caja->append(scroll);
        grid_paneles_.attach(*caja, col, fila, 1, 1);
    }

   void on_limpiar() {
        txt_codigo_->get_buffer()->set_text("");
        txt_tokens_->get_buffer()->set_text("");
        txt_sintaxis_->get_buffer()->set_text("");
        txt_errores_->get_buffer()->set_text("");
    }

    void on_abrir() {
        auto dialogo = Gtk::FileChooserNative::create(
            "Abrir archivo Romms (*.rms)",
            *this,
            Gtk::FileChooser::Action::OPEN,
            "Abrir",
            "Cancelar"
        );

        auto filtro = Gtk::FileFilter::create();
        filtro->set_name("Archivos Romms (*.rms)");
        filtro->add_pattern("*.rms");
        dialogo->add_filter(filtro);

        dialogo->signal_response().connect([this, dialogo](int response_id) {
            if (response_id == Gtk::ResponseType::ACCEPT) {
                auto archivo = dialogo->get_file();
                if (!archivo) return;
                std::string ruta = archivo->get_path();
                if (!tiene_extension_rms(ruta)) {
                    txt_errores_->get_buffer()->set_text(
                        "Error: solo se permiten archivos con extensión *.rms\nArchivo: " + ruta
                    );
                    return;
                }

                std::ifstream ifs(ruta);
                if (!ifs.is_open()) {
                    txt_errores_->get_buffer()->set_text("Error: no se pudo abrir " + ruta);
                    return;
                }

                std::ostringstream buffer;
                buffer << ifs.rdbuf();
                txt_codigo_->get_buffer()->set_text(buffer.str());
                txt_tokens_->get_buffer()->set_text("");
                txt_errores_->get_buffer()->set_text("");
                ruta_actual_ = ruta;
            }
        });

        dialogo->show();
    }

    void on_guardar() {
        auto guardar_en_ruta = [this](const std::string& ruta_raw) {
            std::string ruta = ruta_raw;
            if (!tiene_extension_rms(ruta)) {
                ruta += ".rms";
            }
            std::ofstream ofs(ruta);
            if (!ofs.is_open()) {
                txt_errores_->get_buffer()->set_text("Error: no se pudo guardar en " + ruta);
                return;
            }
            ofs << txt_codigo_->get_buffer()->get_text();
            ruta_actual_ = ruta;
            txt_errores_->get_buffer()->set_text("Guardado correctamente en: " + ruta);
        };

        if (!ruta_actual_.empty() && tiene_extension_rms(ruta_actual_)) {
            guardar_en_ruta(ruta_actual_);
            return;
        }

        auto dialogo = Gtk::FileChooserNative::create(
            "Guardar archivo Romms (*.rms)",
            *this,
            Gtk::FileChooser::Action::SAVE,
            "Guardar",
            "Cancelar"
        );
        dialogo->set_current_name("codigo.rms");

        dialogo->signal_response().connect([this, dialogo, guardar_en_ruta](int response_id) {
            if (response_id == Gtk::ResponseType::ACCEPT) {
                auto archivo = dialogo->get_file();
                if (archivo) {
                    guardar_en_ruta(archivo->get_path());
                }
            }
        });

        dialogo->show();
    }

    void on_analizar() {
        std::string codigo = txt_codigo_->get_buffer()->get_text();
        std::istringstream entrada(codigo);

        AnalizadorLexico lexer;
        lexer.analizar(entrada);

        std::ostringstream out_tokens;
        for (const auto& t : lexer.tokens()) {
            out_tokens << "[Línea " << t.linea << "] Código " << t.codigo
                       << " (" << t.categoria << "): " << t.lexema << "\n";
        }
        txt_tokens_->get_buffer()->set_text(out_tokens.str());

        AnalizadorSintactico parser;
        ResultadoSintactico res_sin = parser.analizar(lexer.tokens());

        std::ostringstream out_sintaxis;
        for (const auto& paso : res_sin.traza) {
            out_sintaxis << paso << "\n";
        }
        out_sintaxis << "\nEstado sintáctico: "
                     << (res_sin.aceptado ? "ACEPTADO" : "RECHAZADO") << "\n";
        txt_sintaxis_->get_buffer()->set_text(out_sintaxis.str());

        std::ostringstream out_errores;
        for (const auto& e : lexer.errores()) {
            out_errores << "[Línea " << e.linea << "] Error " << e.codigo
                        << " - " << e.mensaje << " | Lexema: " << e.lexema << "\n";
        }
        for (const auto& err : res_sin.errores) {
            out_errores << "[Línea " << err.linea << "] Error " << err.codigo
                        << " - " << err.mensaje << "\n";
        }
        txt_errores_->get_buffer()->set_text(out_errores.str());
    }
    
};

int main(int argc, char* argv[]) {
    auto app = Gtk::Application::create("org.romms.compiler.gui");
    return app->make_window_and_run<RommsVentana>(argc, argv);
}
