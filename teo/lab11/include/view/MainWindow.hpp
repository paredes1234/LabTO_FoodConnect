#pragma once
#include <QMainWindow>
#include "controller/Controladores.hpp"
class QComboBox;
class QTableWidget;
class QLabel;
class QPushButton;
namespace food {
class MainWindow final : public QMainWindow {
public:
    explicit MainWindow(QWidget* parent=nullptr);
private:
    Inventario modelo_;
    DonacionController registro_;
    DistribucionController distribucion_;
    ExperimentoController experimentos_;
    std::vector<Resultado> resultados_;
    QLabel* metricas_;
    QComboBox *donantes_, *beneficiarios_;
    QTableWidget *organizaciones_, *inventario_, *solicitudes_, *propuesta_, *historial_;
    QLabel *resumen_;
    QPushButton* confirmar_;
    void actualizar();
    void limpiarPropuesta();
    void cargarDemo();
};
}
