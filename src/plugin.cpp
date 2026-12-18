// SPDX-License-Identifier: GPL-2.0-or-later
#include <obs-module.h>
#include <obs-frontend-api.h>
#include <util/bmem.h>
#include "optimizer.hpp"
#include <QAction>
#include <QCheckBox>
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QDir>
#include <QFileInfo>
#include <QFormLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QPointer>
#include <QPushButton>
#include <QSettings>
#include <QStringList>
#include <QString>
#include <QVBoxLayout>
#include <memory>
#include <exception>

OBS_DECLARE_MODULE()
MODULE_EXPORT const char *obs_module_name(void) { return "OBS VCN Switch"; }
MODULE_EXPORT const char *obs_module_description(void) { return "AMD Enhanced Broadcasting VCN selector v0.3.0-alpha"; }

namespace {
using namespace vcnswitch;
constexpr auto tag="[VCN Switch 0.3.0-alpha]";
Config config;
QString config_path;
QString report=QStringLiteral("まだ配信開始テストが実行されていません。");
QPointer<QAction> menu_action;

void load_config()
{
    char *path=obs_module_config_path("settings.ini");
    if(!path) { blog(LOG_WARNING,"%s No config path",tag); return; }
    config_path=QString::fromUtf8(path);
    bfree(path);
    if(config_path.isEmpty())return;
    QSettings s(config_path,QSettings::IniFormat);
    config.enabled=s.value("enabled",true).toBool();
    config.verbose=s.value("verbose",true).toBool();

    config.mode=mode_from_int(s.value("mode",2).toInt());
    config.preset=mode_from_int(s.value("preset",2).toInt(),false);
    if(config.preset==Mode::Keep)config.preset=Mode::Vcn1;
    for(int i=0;i<track_count;++i)
        config.tracks[i]=mode_from_int(s.value(QString("track%1").arg(i),0).toInt(),false);
}
bool save_config(const Config &value)
{
    if(config_path.isEmpty() || !QDir().mkpath(QFileInfo(config_path).absolutePath()))return false;
    QSettings s(config_path,QSettings::IniFormat);
    s.setValue("enabled",value.enabled);s.setValue("verbose",value.verbose);

    s.setValue("mode",static_cast<int>(value.mode));
    s.setValue("preset",static_cast<int>(value.preset));
    for(int i=0;i<track_count;++i)s.setValue(QString("track%1").arg(i),static_cast<int>(value.tracks[i]));
    s.sync();return s.status()==QSettings::NoError;
}
struct Counts { unsigned found{},updated{},skipped{},failed{}; QStringList lines; };
void note(Counts &c,int level,const std::string &message)
{
    c.lines.append(QString::fromStdString(message));
    if(config.verbose || level==LOG_WARNING)blog(level,"%s %s",tag,message.c_str());
}
struct DataRelease { void operator()(obs_data_t *p)const{if(p)obs_data_release(p);} };
using Data=std::unique_ptr<obs_data_t,DataRelease>;
bool apply_encoder(void *param,obs_encoder_t *encoder)
{
    auto &c=*static_cast<Counts*>(param);
    try {
        const char *raw_name=obs_encoder_get_name(encoder);
        const auto index=track_index(raw_name?raw_name:"");
        if(!index)return true;
        ++c.found;
        const char *id=obs_encoder_get_id(encoder);const char *codec=obs_encoder_get_codec(encoder);
        const auto keys=keys_for(id?id:"",codec?codec:"");
        const auto mode=config.for_track(*index);
        const std::string identity=std::string(raw_name)+" (id="+(id?id:"")+", codec="+(codec?codec:"")+", mode="+mode_name(mode)+")";
        if(!keys||mode==Mode::Keep||obs_encoder_active(encoder)){
            ++c.skipped; note(c,LOG_INFO,"Skipped: "+identity);return true;
        }
        Data original(obs_encoder_get_settings(encoder));
        if(!original){++c.failed;note(c,LOG_WARNING,"No settings: "+identity);return true;}
        const char *raw=obs_data_get_string(original.get(),"ffmpeg_opts");
        auto result=rewrite(raw?raw:"",*keys,mode);original.reset();
        if(!result){++c.failed;note(c,LOG_WARNING,"Malformed existing options: "+identity);return true;}
        Data changes(obs_data_create());
        if(!changes){++c.failed;note(c,LOG_WARNING,"No settings allocation: "+identity);return true;}
        obs_data_set_string(changes.get(),"ffmpeg_opts",result->options.c_str());
        obs_encoder_update(encoder,changes.get());
        changes.reset();
        Data after(obs_encoder_get_settings(encoder));
        const char *actual=after?obs_data_get_string(after.get(),"ffmpeg_opts"):nullptr;
        if(actual&&result->options==actual){++c.updated;note(c,LOG_INFO,"Setting saved: "+identity+" "+result->detail);}
        else{++c.failed;note(c,LOG_WARNING,"Readback failed: "+identity);}
    }catch(const std::exception &ex){++c.failed;blog(LOG_WARNING,"%s Exception: %s",tag,ex.what());}
    catch(...){++c.failed;blog(LOG_WARNING,"%s Unknown encoder exception",tag);}
    return true;
}
void on_event(enum obs_frontend_event event,void *)
{
    if(event!=OBS_FRONTEND_EVENT_STREAMING_STARTING)return;
    if(!config.enabled){report="VCN Switch disabled; no changes.";blog(LOG_INFO,"%s Disabled",tag);return;}
    Counts c;
    for(unsigned i=0;i<64;++i){
        const auto name=std::string(prefix)+std::to_string(i);
        if(auto *encoder=obs_get_encoder_by_name(name.c_str())){
            apply_encoder(&c,encoder);
            obs_encoder_release(encoder);
        }
    }
    QString summary=QString("found=%1 updated=%2 skipped=%3 failed=%4; VCN routing not verified")
        .arg(c.found).arg(c.updated).arg(c.skipped).arg(c.failed);
    if(!c.found)note(c,LOG_WARNING,"No multitrack encoders found. Normal stream or unsupported OBS timing.");
    report=summary+"\n"+c.lines.join("\n");
    blog(LOG_INFO,"%s %s",tag,qPrintable(summary));
}
void open_dialog()
{
    auto *parent=static_cast<QWidget*>(obs_frontend_get_main_window());
    QDialog dlg(parent);
    dlg.setWindowTitle("OBS VCN Switch v0.3.0-alpha");
    dlg.setMinimumWidth(420);
    auto *layout=new QVBoxLayout(&dlg);
    auto *hint=new QLabel(QStringLiteral("AMD H.264 / HEVC • Enhanced Broadcasting\n設定は次回配信開始時に適用されます。"),&dlg);
    hint->setWordWrap(true);layout->addWidget(hint);
    auto *enable=new QCheckBox(QStringLiteral("VCN Switch を有効にする"),&dlg);
    enable->setChecked(config.enabled);layout->addWidget(enable);
    auto *form=new QFormLayout;layout->addLayout(form);
    auto *preset=new QComboBox(&dlg);
    preset->addItem(QStringLiteral("SmartAccess Video（自動分散）"),0);
    preset->addItem(QStringLiteral("VCN 0（実験的）"),1);
    preset->addItem(QStringLiteral("VCN 1（実験的）"),2);
    preset->setCurrentIndex(preset->findData(static_cast<int>(config.preset)));
    preset->setEnabled(config.enabled);
    form->addRow(QStringLiteral("配信エンコーダー"),preset);
    QObject::connect(enable,&QCheckBox::toggled,preset,&QWidget::setEnabled);
    auto *details_button=new QPushButton(QStringLiteral("直近の診断結果を表示"),&dlg);
    details_button->setCheckable(true);layout->addWidget(details_button);
    auto *details=new QPlainTextEdit(report,&dlg);
    details->setReadOnly(true);details->setVisible(false);layout->addWidget(details);
    QObject::connect(details_button,&QPushButton::toggled,&dlg,[&](bool show){details->setVisible(show);dlg.adjustSize();});
    auto *buttons=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel,&dlg);
    layout->addWidget(buttons);
    QObject::connect(buttons,&QDialogButtonBox::rejected,&dlg,&QDialog::reject);
    QObject::connect(buttons,&QDialogButtonBox::accepted,&dlg,[&]{
        Config next=config;
        next.enabled=enable->isChecked();
        next.preset=mode_from_int(preset->currentData().toInt(),false);
        next.advanced=false;
        if(!save_config(next)){
            QMessageBox::warning(&dlg,QStringLiteral("保存失敗"),QStringLiteral("設定ファイルを保存できませんでした。"));
            return;
        }
        config=next;dlg.accept();
    });
    dlg.exec();
}
}
bool obs_module_load(void)
{
    try{
        load_config();
        menu_action=static_cast<QAction*>(obs_frontend_add_tools_menu_qaction("OBS VCN Switch"));
        if(!menu_action){blog(LOG_WARNING,"%s Tools menu unavailable",tag);return false;}
        QObject::connect(menu_action.data(),&QAction::triggered,menu_action.data(),[]{open_dialog();});
        obs_frontend_add_event_callback(on_event,nullptr);
        blog(LOG_INFO,"%s Loaded; waiting for STREAMING_STARTING",tag);
        return true;
    }catch(...){if(menu_action)delete menu_action.data();blog(LOG_WARNING,"%s Load failed",tag);return false;}
}
void obs_module_unload(void)
{
    obs_frontend_remove_event_callback(on_event,nullptr);
    if(menu_action)delete menu_action.data();
}
