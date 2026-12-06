#include "view/MainWindow.hpp"
#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QTabWidget>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QTableWidget>
#include <QHeaderView>
#include <QLineEdit>
#include <QSpinBox>
#include <QComboBox>
#include <QCheckBox>
#include <QDateEdit>
#include <QDate>
#include <QMessageBox>
#include <QStatusBar>
#include <QStringList>
#include <exception>
#include <functional>
#include <utility>
#include <QVariant>
#include <QAbstractItemView>

namespace food {
namespace {
QString q(const std::string& s) { return QString::fromStdString(s); }
QString num(int x) { return QString::number(x); }
QTableWidget* tabla(const QStringList& columnas) {
    auto* t=new QTableWidget(0,columnas.size());
    t->setHorizontalHeaderLabels(columnas);
    t->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    t->verticalHeader()->hide();
    t->setEditTriggers(QAbstractItemView::NoEditTriggers);
    t->setSelectionBehavior(QAbstractItemView::SelectRows);
    t->setAlternatingRowColors(true);
    return t;
}
void fila(QTableWidget* t,const QStringList& valores) {
    int r=t->rowCount(); t->insertRow(r);
    for(int i=0;i<valores.size();++i) t->setItem(r,i,new QTableWidgetItem(valores.at(i)));
}
QSpinBox* cantidad() { auto* x=new QSpinBox; x->setRange(1,1000000); x->setValue(10); x->setSuffix(" kg"); return x; }
QLineEdit* texto(const QString& ejemplo) { auto* x=new QLineEdit; x->setPlaceholderText(ejemplo); return x; }
QGroupBox* formulario(const QString& titulo,QFormLayout*& form) { auto* g=new QGroupBox(titulo); form=new QFormLayout(g); return g; }
}
MainWindow::MainWindow(QWidget* parent): QMainWindow(parent), modelo_(QDate::currentDate().toString(Qt::ISODate).toStdString()),registro_(modelo_),distribucion_(modelo_) {
    setWindowTitle("FoodConnect | Laboratorio 10"); resize(1100,720); setMinimumSize(760,500);
    auto* central=new QWidget; setCentralWidget(central); auto* principal=new QVBoxLayout(central);
    principal->setContentsMargins(22,18,22,18); principal->setSpacing(12);
    auto* titulo=new QLabel("FoodConnect"); titulo->setObjectName("titulo");
    auto* subtitulo=new QLabel("Gestión de donaciones de alimentos · Prototipo MVC 0.1");
    subtitulo->setObjectName("subtitulo"); principal->addWidget(titulo); principal->addWidget(subtitulo);
    auto* barra=new QHBoxLayout; resumen_=new QLabel; resumen_->setWordWrap(true); barra->addWidget(resumen_,1);
    auto* demo=new QPushButton("Cargar datos de ejemplo"); barra->addWidget(demo); principal->addLayout(barra);
    auto* tabs=new QTabWidget; principal->addWidget(tabs,1);
    auto conectar=[this](QPushButton* b,std::function<void()> accion){
        connect(b,&QPushButton::clicked,this,[this,accion=std::move(accion)](){
            try { accion(); } catch(const std::exception& e) { QMessageBox::warning(this,"FoodConnect",QString::fromUtf8(e.what())); }
        });
    };
    // Vista de organizaciones
    auto* org=new QWidget; auto* ol=new QVBoxLayout(org); auto* forms=new QHBoxLayout;
    QFormLayout *fd,*fb; auto* gd=formulario("Registrar donante",fd); auto* gb=formulario("Registrar beneficiario",fb);
    auto* nd=texto("Ej. Mercado A"); auto* nb=texto("Ej. Comedor A"); auto* cb=cantidad();
    auto* bd=new QPushButton("Registrar donante"); auto* bb=new QPushButton("Registrar beneficiario");
    fd->addRow("Nombre",nd); fd->addRow(bd); fb->addRow("Nombre",nb); fb->addRow("Capacidad diaria",cb); fb->addRow(bb);
    forms->addWidget(gd); forms->addWidget(gb); ol->addLayout(forms);
    organizaciones_=tabla({"Tipo","ID","Organización","Capacidad diaria"}); ol->addWidget(organizaciones_,1); tabs->addTab(org,"Organizaciones");
    // Vista de donaciones
    auto* dv=new QWidget; auto* dl=new QVBoxLayout(dv); QFormLayout* df; auto* dg=formulario("Nueva donación",df);
    donantes_=new QComboBox; auto* pd=texto("Ej. arroz"); auto* kd=cantidad(); auto* vd=new QDateEdit(QDate::currentDate().addDays(2));
    vd->setCalendarPopup(true); vd->setDisplayFormat("yyyy-MM-dd"); vd->setDateRange(QDate(1900,1,1),QDate(9999,12,31));
    auto* aprobado=new QCheckBox("Aptitud revisada por una persona responsable (simulada)");
    auto* rd=new QPushButton("Registrar donación");
    df->addRow("Donante",donantes_); df->addRow("Producto",pd); df->addRow("Cantidad",kd); df->addRow("Vencimiento",vd); df->addRow(aprobado); df->addRow(rd);
    dl->addWidget(dg); inventario_=tabla({"Lote","Donante","Producto","Disponible (kg)","Vencimiento","Estado"}); dl->addWidget(inventario_,1); tabs->addTab(dv,"Donaciones e inventario");
    // Vista de solicitudes
    auto* sv=new QWidget; auto* sl=new QVBoxLayout(sv); QFormLayout* sf; auto* sg=formulario("Nueva solicitud",sf);
    beneficiarios_=new QComboBox; auto* ps=texto("Ej. arroz"); auto* ks=cantidad(); auto* rs=new QPushButton("Registrar solicitud");
    sf->addRow("Beneficiario",beneficiarios_); sf->addRow("Producto",ps); sf->addRow("Cantidad solicitada",ks); sf->addRow(rs);
    sl->addWidget(sg); solicitudes_=tabla({"ID","Beneficiario","Producto","Pendiente (kg)"}); sl->addWidget(solicitudes_,1); tabs->addTab(sv,"Solicitudes");
    // Vista de distribución
    auto* av=new QWidget; auto* al=new QVBoxLayout(av);
    auto* aviso=new QLabel("Método inicial FIFO: se atienden lotes y solicitudes por orden de registro. Revise antes de confirmar. Las asignaciones son simuladas, no entregas físicas."); aviso->setWordWrap(true); al->addWidget(aviso);
    auto* acciones=new QHBoxLayout; auto* generar=new QPushButton("Generar propuesta FIFO"); confirmar_=new QPushButton("Confirmar asignaciones"); confirmar_->setEnabled(false);
    acciones->addWidget(generar); acciones->addWidget(confirmar_); al->addLayout(acciones);
    al->addWidget(new QLabel("Vista previa")); propuesta_=tabla({"Lote","Solicitud","Beneficiario","Cantidad (kg)"}); al->addWidget(propuesta_,1);
    al->addWidget(new QLabel("Asignaciones confirmadas en esta sesión")); historial_=tabla({"Lote","Solicitud","Beneficiario","Cantidad (kg)"}); al->addWidget(historial_,1); tabs->addTab(av,"Distribución");
    conectar(bd,[=,this]{ registro_.registrarDonante(nd->text().toStdString()); nd->clear(); limpiarPropuesta(); actualizar(); });
    conectar(bb,[=,this]{ registro_.registrarBeneficiario(nb->text().toStdString(),cb->value()); nb->clear(); limpiarPropuesta(); actualizar(); });
    conectar(rd,[=,this]{ registro_.registrarDonacion(donantes_->currentData().toInt(),pd->text().toStdString(),kd->value(),vd->date().toString(Qt::ISODate).toStdString(),aprobado->isChecked()); pd->clear(); aprobado->setChecked(false); limpiarPropuesta(); actualizar(); });
    conectar(rs,[=,this]{ registro_.registrarSolicitud(beneficiarios_->currentData().toInt(),ps->text().toStdString(),ks->value()); ps->clear(); limpiarPropuesta(); actualizar(); });
    conectar(generar,[this]{
        propuesta_->setRowCount(0); confirmar_->setEnabled(false);
        const auto& filas=distribucion_.generar();
        for(const auto& a:filas) fila(propuesta_,{num(a.donacionId),num(a.solicitudId),q(modelo_.beneficiarios().at(a.beneficiarioId-1).nombre),num(a.cantidadKg)});
        confirmar_->setEnabled(!filas.empty()); statusBar()->showMessage(filas.empty()?"No existen asignaciones elegibles.":"Propuesta generada. Inventario aún sin cambios.",6000);
    });
    conectar(confirmar_,[this]{ distribucion_.confirmar(); limpiarPropuesta(); actualizar(); statusBar()->showMessage("Asignaciones confirmadas. Inventario actualizado.",6000); });
    conectar(demo,[this,demo]{ cargarDemo(); demo->setEnabled(false); limpiarPropuesta(); actualizar(); statusBar()->showMessage("Datos sintéticos cargados.",5000); });
    setStyleSheet(R"(QMainWindow,QWidget { background:#f5f8f6; color:#20362e; font-size:13px; }
      QLabel#titulo { font-size:28px; font-weight:bold; color:#14533d; } QLabel#subtitulo { color:#52675e; }
      QGroupBox { font-weight:bold; border:1px solid #b9cdc3; border-radius:7px; margin-top:12px; padding:12px 10px 8px; }
      QGroupBox::title { subcontrol-origin:margin; left:10px; padding:0 5px; }
      QLineEdit,QSpinBox,QComboBox,QDateEdit { background:white; border:1px solid #b9cdc3; border-radius:4px; padding:5px; min-height:23px; }
      QPushButton { background:#176348; color:white; border:0; border-radius:5px; padding:9px 13px; font-weight:bold; }
      QPushButton:hover { background:#207c5b; } QPushButton:disabled { background:#a4b6ac; color:#f3f5f4; }
      QTabBar::tab { padding:10px 16px; background:#e2ece6; } QTabBar::tab:selected { background:#176348; color:white; }
      QTableWidget { background:white; alternate-background-color:#edf5ef; gridline-color:#ccd9d1; border:1px solid #b9cdc3; }
      QHeaderView::section { background:#dceae1; color:#20362e; padding:8px; border:1px solid #c7d7ce; }
    )");
    actualizar(); statusBar()->showMessage("Datos en memoria · una jornada simulada · máximo 100 kg diarios");
}
void MainWindow::limpiarPropuesta(){ distribucion_.invalidar(); propuesta_->setRowCount(0); confirmar_->setEnabled(false); }
void MainWindow::actualizar(){
    int did=donantes_->currentData().toInt(), bid=beneficiarios_->currentData().toInt();
    donantes_->clear(); beneficiarios_->clear(); organizaciones_->setRowCount(0); inventario_->setRowCount(0); solicitudes_->setRowCount(0); historial_->setRowCount(0);
    for(const auto& d:modelo_.donantes()){ donantes_->addItem(q(d.nombre),d.id); fila(organizaciones_,{"Donante",num(d.id),q(d.nombre),"—"}); }
    for(const auto& b:modelo_.beneficiarios()){ beneficiarios_->addItem(q(b.nombre),b.id); fila(organizaciones_,{"Beneficiario",num(b.id),q(b.nombre),num(b.capacidadKg)+" kg"}); }
    if(donantes_->findData(did)>=0) donantes_->setCurrentIndex(donantes_->findData(did));
    if(beneficiarios_->findData(bid)>=0) beneficiarios_->setCurrentIndex(beneficiarios_->findData(bid));
    for(const auto& d:modelo_.donaciones()){
        QString estado=d.vencimiento<modelo_.fecha()?"Vencido":!d.aprobado?"No aprobado":d.disponibleKg==0?"Agotado":"Disponible";
        fila(inventario_,{num(d.id),q(modelo_.donantes().at(d.donanteId-1).nombre),q(d.producto),num(d.disponibleKg),q(d.vencimiento),estado});
    }
    for(const auto& s:modelo_.solicitudes()) fila(solicitudes_,{num(s.id),q(modelo_.beneficiarios().at(s.beneficiarioId-1).nombre),q(s.producto),num(s.pendienteKg)});
    for(const auto& a:modelo_.historial()) fila(historial_,{num(a.donacionId),num(a.solicitudId),q(modelo_.beneficiarios().at(a.beneficiarioId-1).nombre),num(a.cantidadKg)});
    resumen_->setText(QString("Fecha: %1  |  Donantes: %2  |  Beneficiarios: %3  |  Capacidad restante: %4 kg").arg(q(modelo_.fecha())).arg(static_cast<int>(modelo_.donantes().size())).arg(static_cast<int>(modelo_.beneficiarios().size())).arg(modelo_.capacidadRestante()));
}
void MainWindow::cargarDemo(){
    auto d=registro_.registrarDonante("Supermercado A (ficticio)");
    auto a=registro_.registrarBeneficiario("Comedor A (ficticio)",40);
    auto b=registro_.registrarBeneficiario("Comedor B (ficticio)",60);
    auto c=registro_.registrarBeneficiario("Comedor C (ficticio)",60);
    registro_.registrarDonacion(d,"arroz",100,QDate::currentDate().addDays(2).toString(Qt::ISODate).toStdString(),true);
    registro_.registrarSolicitud(a,"arroz",40); registro_.registrarSolicitud(b,"arroz",60); registro_.registrarSolicitud(c,"arroz",60);
}
}
