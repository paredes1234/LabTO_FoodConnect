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
#include <QDoubleSpinBox>
#include <QFileDialog>
#include <cmath>

namespace food {
namespace {
QString q(const std::string& s) { return QString::fromStdString(s); }
QString num(int x) { return QString::number(x); }
QString dec(double x,int n=2){return std::isfinite(x)?QString::number(x,'f',n):QString("N/A");}
QDoubleSpinBox* coord(){auto* s=new QDoubleSpinBox; s->setRange(-10000,10000);s->setDecimals(2);s->setSuffix(" km");return s;}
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
    setWindowTitle("FoodConnect | Laboratorio 11"); resize(1100,720); setMinimumSize(760,500);
    auto* central=new QWidget; setCentralWidget(central); auto* principal=new QVBoxLayout(central);
    principal->setContentsMargins(22,18,22,18); principal->setSpacing(12);
    auto* titulo=new QLabel("FoodConnect"); titulo->setObjectName("titulo");
    auto* subtitulo=new QLabel("Gestión de donaciones de alimentos · Versión MVC 1.0");
    subtitulo->setObjectName("subtitulo"); principal->addWidget(titulo); principal->addWidget(subtitulo);
    auto* barra=new QHBoxLayout; resumen_=new QLabel; resumen_->setWordWrap(true); barra->addWidget(resumen_,1);
    auto* demo=new QPushButton("Cargar datos de ejemplo"); barra->addWidget(demo); auto* dia=new QPushButton("Siguiente día");barra->addWidget(dia); principal->addLayout(barra);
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
    auto* dx=coord();auto* dy=coord();auto* bx=coord();auto* by=coord();auto* prioridad=new QComboBox;prioridad->addItems({"Baja","Media","Alta"});prioridad->setCurrentIndex(1);
    auto* bd=new QPushButton("Registrar donante"); auto* bb=new QPushButton("Registrar beneficiario");
    fd->addRow("Nombre",nd);fd->addRow("X simulada",dx);fd->addRow("Y simulada",dy); fd->addRow(bd); fb->addRow("Nombre",nb); fb->addRow("Capacidad diaria",cb);fb->addRow("X simulada",bx);fb->addRow("Y simulada",by);fb->addRow("Prioridad",prioridad); fb->addRow(bb);
    forms->addWidget(gd); forms->addWidget(gb); ol->addLayout(forms);
    organizaciones_=tabla({"Tipo","ID","Organización","Capacidad diaria","X (km)","Y (km)","Prioridad"}); ol->addWidget(organizaciones_,1); tabs->addTab(org,"Organizaciones");
    // Vista de donaciones
    auto* dv=new QWidget; auto* dl=new QVBoxLayout(dv); QFormLayout* df; auto* dg=formulario("Nueva donación",df);
    donantes_=new QComboBox; auto* pd=texto("Ej. arroz"); auto* kd=cantidad(); auto* vd=new QDateEdit(QDate::currentDate().addDays(2));
    vd->setCalendarPopup(true); vd->setDisplayFormat("yyyy-MM-dd"); vd->setDateRange(QDate(1900,1,1),QDate(9999,12,31));
    auto* aprobado=new QCheckBox("Aptitud revisada por una persona responsable (simulada)");
    auto* tipo=new QComboBox;tipo->addItems({"No perecedero","Perecedero"});auto* conservacion=new QCheckBox("Conservación adecuada revisada (para perecederos)");
    auto* rd=new QPushButton("Registrar donación");
    df->addRow("Donante",donantes_); df->addRow("Producto",pd); df->addRow("Cantidad",kd); df->addRow("Vencimiento",vd); df->addRow("Tipo",tipo);df->addRow(aprobado);df->addRow(conservacion); df->addRow(rd);
    dl->addWidget(dg); inventario_=tabla({"Lote","Donante","Producto","Disponible (kg)","Vencimiento","Estado"}); dl->addWidget(inventario_,1); tabs->addTab(dv,"Donaciones e inventario");
    // Vista de solicitudes
    auto* sv=new QWidget; auto* sl=new QVBoxLayout(sv); QFormLayout* sf; auto* sg=formulario("Nueva solicitud",sf);
    beneficiarios_=new QComboBox; auto* ps=texto("Ej. arroz"); auto* ks=cantidad(); auto* rs=new QPushButton("Registrar solicitud");
    sf->addRow("Beneficiario",beneficiarios_); sf->addRow("Producto",ps); sf->addRow("Cantidad solicitada",ks); sf->addRow(rs);
    sl->addWidget(sg); solicitudes_=tabla({"ID","Beneficiario","Producto","Pendiente (kg)"}); sl->addWidget(solicitudes_,1); tabs->addTab(sv,"Solicitudes");
    // Vista de distribución
    auto* av=new QWidget; auto* al=new QVBoxLayout(av);
    auto* aviso=new QLabel("FIFO: orden de registro. Multicriterio: FEFO y puntuación de necesidad, proximidad y prioridad. Revise antes de confirmar. Las asignaciones son simuladas."); aviso->setWordWrap(true); al->addWidget(aviso);
    auto* acciones=new QHBoxLayout; auto* metodo=new QComboBox;metodo->addItems({"FIFO","Multicriterio (FEFO)"});acciones->addWidget(metodo);auto* generar=new QPushButton("Generar propuesta"); confirmar_=new QPushButton("Confirmar asignaciones"); confirmar_->setEnabled(false);
    acciones->addWidget(generar); acciones->addWidget(confirmar_); al->addLayout(acciones);
    al->addWidget(new QLabel("Vista previa")); propuesta_=tabla({"Lote","Solicitud","Beneficiario","Cantidad (kg)"}); al->addWidget(propuesta_,1);
    al->addWidget(new QLabel("Asignaciones confirmadas en esta sesión")); historial_=tabla({"Lote","Solicitud","Beneficiario","Cantidad (kg)"}); al->addWidget(historial_,1); tabs->addTab(av,"Distribución");
    // Reportes del estado actual y evaluación de escenarios independientes.
    auto* rv=new QWidget;auto* rl=new QVBoxLayout(rv);metricas_=new QLabel;metricas_->setWordWrap(true);rl->addWidget(metricas_);
    auto* opciones=new QHBoxLayout;auto* hilos=new QSpinBox;hilos->setRange(1,30);hilos->setValue(4);auto* comparar=new QPushButton("Evaluar 30 escenarios");auto* exportar=new QPushButton("Exportar CSV");exportar->setEnabled(false);opciones->addWidget(new QLabel("Hilos"));opciones->addWidget(hilos);opciones->addWidget(comparar);opciones->addWidget(exportar);rl->addLayout(opciones);
    auto* resultados=tabla({"Escenario","Demanda","Método","Asignado kg","Aprov. %","Desp. %","Cobertura %","Jain","km","ms"});rl->addWidget(resultados,1);tabs->addTab(rv,"Evaluación");
    conectar(comparar,[=,this]{resultados_=experimentos_.ejecutar(static_cast<unsigned>(hilos->value()));resultados->setRowCount(0);for(const auto& r:resultados_){const auto& m=r.indicadores;fila(resultados,{num(r.escenario),q(r.demanda),r.metodo==Metodo::FIFO?"FIFO":"Multicriterio",num(m.entregados),dec(m.aprovechamiento),dec(m.desperdicio),dec(m.cobertura),dec(m.jain,3),dec(m.distancia),dec(m.tiempoMs,4)});}exportar->setEnabled(true);statusBar()->showMessage("60 ejecuciones completadas; no modifican la sesión.",6000);});
    conectar(exportar,[=,this]{auto ruta=QFileDialog::getSaveFileName(this,"Guardar resultados","resultados.csv","CSV (*.csv)");if(!ruta.isEmpty())experimentos_.exportar(resultados_,ruta.toStdString());});
    connect(metodo,&QComboBox::currentIndexChanged,this,[this](int){limpiarPropuesta();});
    conectar(dia,[this]{distribucion_.avanzarDia();limpiarPropuesta();actualizar();statusBar()->showMessage("Nueva jornada simulada: capacidades restablecidas.",6000);});
    conectar(bd,[=,this]{ registro_.registrarDonante(nd->text().toStdString(),dx->value(),dy->value()); nd->clear(); limpiarPropuesta(); actualizar(); });
    conectar(bb,[=,this]{ registro_.registrarBeneficiario(nb->text().toStdString(),cb->value(),bx->value(),by->value(),prioridad->currentIndex()); nb->clear(); limpiarPropuesta(); actualizar(); });
    conectar(rd,[=,this]{ registro_.registrarDonacion(donantes_->currentData().toInt(),pd->text().toStdString(),kd->value(),vd->date().toString(Qt::ISODate).toStdString(),aprobado->isChecked(),tipo->currentIndex()==0?TipoAlimento::NoPerecedero:TipoAlimento::Perecedero,conservacion->isChecked()); pd->clear(); aprobado->setChecked(false);conservacion->setChecked(false); limpiarPropuesta(); actualizar(); });
    conectar(rs,[=,this]{ registro_.registrarSolicitud(beneficiarios_->currentData().toInt(),ps->text().toStdString(),ks->value()); ps->clear(); limpiarPropuesta(); actualizar(); });
    conectar(generar,[this,metodo]{
        propuesta_->setRowCount(0); confirmar_->setEnabled(false);
        const auto& filas=distribucion_.generar(metodo->currentIndex()==0?Metodo::FIFO:Metodo::Multicriterio);
        for(const auto& a:filas) fila(propuesta_,{num(a.donacionId),num(a.solicitudId),q(modelo_.beneficiarios().at(a.beneficiarioId-1).nombre),num(a.cantidadKg)});
        confirmar_->setEnabled(!filas.empty()); statusBar()->showMessage(filas.empty()?"No existen asignaciones elegibles.":"Propuesta generada. Inventario aún sin cambios.",6000);
    });
    conectar(confirmar_,[this]{ distribucion_.confirmar(); limpiarPropuesta(); actualizar(); statusBar()->showMessage("Asignaciones confirmadas. Inventario actualizado.",6000); });
    conectar(demo,[this,demo]{ if(!modelo_.donantes().empty()||!modelo_.beneficiarios().empty())throw std::invalid_argument("Abra una sesión nueva para cargar el ejemplo."); cargarDemo(); demo->setEnabled(false); limpiarPropuesta(); actualizar(); statusBar()->showMessage("Datos sintéticos cargados.",5000); });
    setStyleSheet(R"(QMainWindow,QWidget { background:#f5f8f6; color:#20362e; font-size:13px; }
      QLabel#titulo { font-size:28px; font-weight:bold; color:#14533d; } QLabel#subtitulo { color:#52675e; }
      QGroupBox { font-weight:bold; border:1px solid #b9cdc3; border-radius:7px; margin-top:12px; padding:12px 10px 8px; }
      QGroupBox::title { subcontrol-origin:margin; left:10px; padding:0 5px; }
      QLineEdit,QSpinBox,QDoubleSpinBox,QComboBox,QDateEdit { background:white; border:1px solid #b9cdc3; border-radius:4px; padding:5px; min-height:23px; }
      QPushButton { background:#176348; color:white; border:0; border-radius:5px; padding:9px 13px; font-weight:bold; }
      QPushButton:hover { background:#207c5b; } QPushButton:disabled { background:#a4b6ac; color:#f3f5f4; }
      QTabBar::tab { padding:10px 16px; background:#e2ece6; } QTabBar::tab:selected { background:#176348; color:white; }
      QTableWidget { background:white; alternate-background-color:#edf5ef; gridline-color:#ccd9d1; border:1px solid #b9cdc3; }
      QHeaderView::section { background:#dceae1; color:#20362e; padding:8px; border:1px solid #c7d7ce; }
    )");
    actualizar(); statusBar()->showMessage("Datos en memoria · jornadas simuladas · máximo 100 kg diarios");
}
void MainWindow::limpiarPropuesta(){ distribucion_.invalidar(); propuesta_->setRowCount(0); confirmar_->setEnabled(false); }
void MainWindow::actualizar(){
    int did=donantes_->currentData().toInt(), bid=beneficiarios_->currentData().toInt();
    donantes_->clear(); beneficiarios_->clear(); organizaciones_->setRowCount(0); inventario_->setRowCount(0); solicitudes_->setRowCount(0); historial_->setRowCount(0);
    for(const auto& d:modelo_.donantes()){ donantes_->addItem(q(d.nombre),d.id); fila(organizaciones_,{"Donante",num(d.id),q(d.nombre),"—",dec(d.x),dec(d.y),"—"}); }
    for(const auto& b:modelo_.beneficiarios()){ beneficiarios_->addItem(q(b.nombre),b.id); fila(organizaciones_,{"Beneficiario",num(b.id),q(b.nombre),num(b.capacidadKg)+" kg",dec(b.x),dec(b.y),b.prioridad==2?"Alta":b.prioridad==1?"Media":"Baja"}); }
    if(donantes_->findData(did)>=0) donantes_->setCurrentIndex(donantes_->findData(did));
    if(beneficiarios_->findData(bid)>=0) beneficiarios_->setCurrentIndex(beneficiarios_->findData(bid));
    for(const auto& d:modelo_.donaciones()){
        QString estado=d.vencimiento<modelo_.fecha()?"Vencido":!d.aprobado?"No aprobado":d.disponibleKg==0?"Agotado":!modelo_.apta(d)?"No apto":"Disponible";
        fila(inventario_,{num(d.id),q(modelo_.donantes().at(d.donanteId-1).nombre),q(d.producto),num(d.disponibleKg),q(d.vencimiento),estado});
    }
    for(const auto& s:modelo_.solicitudes()) fila(solicitudes_,{num(s.id),q(modelo_.beneficiarios().at(s.beneficiarioId-1).nombre),q(s.producto),num(s.pendienteKg)});
    for(const auto& a:modelo_.historial()) fila(historial_,{num(a.donacionId),num(a.solicitudId),q(modelo_.beneficiarios().at(a.beneficiarioId-1).nombre),num(a.cantidadKg)});
    auto m=medir(modelo_);metricas_->setText(QString("Sesión simulada | Confirmados: %1 kg | Vencidos: %2 kg | Aprovechamiento: %3 % | Cobertura: %4 % | Jain: %5 | Distancia: %6 km").arg(m.entregados).arg(m.vencidos).arg(dec(m.aprovechamiento)).arg(dec(m.cobertura)).arg(dec(m.jain,3)).arg(dec(m.distancia)));
    resumen_->setText(QString("Fecha: %1  |  Donantes: %2  |  Beneficiarios: %3  |  Capacidad restante: %4 kg").arg(q(modelo_.fecha())).arg(static_cast<int>(modelo_.donantes().size())).arg(static_cast<int>(modelo_.beneficiarios().size())).arg(modelo_.capacidadRestante()));
}
void MainWindow::cargarDemo(){
    auto d=registro_.registrarDonante("Supermercado A (ficticio)",0,0);
    auto a=registro_.registrarBeneficiario("Comedor A (ficticio)",40,2,0,2);
    auto b=registro_.registrarBeneficiario("Comedor B (ficticio)",60,8,0,1);
    auto c=registro_.registrarBeneficiario("Comedor C (ficticio)",60,3,0,2);
    registro_.registrarDonacion(d,"arroz",100,sumarDias(modelo_.fecha(),2),true);
    registro_.registrarSolicitud(a,"arroz",40); registro_.registrarSolicitud(b,"arroz",60); registro_.registrarSolicitud(c,"arroz",60);
}
}
