// SPDX-License-Identifier: GPL-2.0-or-later
#include <obs-module.h>
#include <obs-frontend-api.h>
#include <util/bmem.h>
#include "optimizer.hpp"
#include <QAction>
#include <QApplication>
#include <QClipboard>
#include <QDateTime>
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
#include <QStandardItemModel>
#include <QStringList>
#include <QString>
#include <QVBoxLayout>
#include <memory>
#include <algorithm>
#include <exception>
#ifdef _WIN32
#include <dxgi.h>
#include <d3d11.h>
#include <AMF/core/Factory.h>
#include <AMF/components/VideoEncoderVCE.h>
#include <AMF/components/VideoEncoderHEVC.h>
#include <wrl/client.h>
#endif

OBS_DECLARE_MODULE()
MODULE_EXPORT const char *obs_module_name(void) { return "OBS VCN Switch"; }
MODULE_EXPORT const char *obs_module_description(void) { return "AMD Enhanced Broadcasting VCN selector v1.0.0"; }

namespace {
using namespace vcnswitch;
constexpr auto tag="[VCN Switch 1.0.0]";
Config config;
QString config_path;
QString report;
QString last_time;
bool ja() { const char *locale=obs_get_locale(); return japanese_locale(locale?locale:""); }
QString tr(const char *jp,const char *en) { return QString::fromUtf8(ja()?jp:en); }
struct GpuInfo {
    bool complete=false;
    QStringList amd;
    std::vector<EncoderCaps> caps;
    bool vcn1_available() const { return can_select_vcn1(complete,caps); }
};
#ifdef _WIN32
// Query only capabilities. No encoder Init(), frame submission or changes to OBS.
struct AmfLibrary {
    HMODULE module=nullptr;
    amf::AMFFactory *factory=nullptr;
    AmfLibrary() {
        // Reuse the runtime loaded by OBS, taking our own reference.
        if(!GetModuleHandleExW(0,AMF_DLL_NAME,&module))
            module=LoadLibraryExW(AMF_DLL_NAME,nullptr,LOAD_LIBRARY_SEARCH_SYSTEM32);
        if(!module)return;
        auto init=reinterpret_cast<AMFInit_Fn>(GetProcAddress(module,AMF_INIT_FUNCTION_NAME));
        if(!init || init(AMF_FULL_VERSION,&factory)!=AMF_OK)factory=nullptr;
    }
    ~AmfLibrary(){if(module)FreeLibrary(module);}
    AmfLibrary(const AmfLibrary&)=delete;
    AmfLibrary& operator=(const AmfLibrary&)=delete;
};
std::optional<unsigned> query_instances(amf::AMFFactory *factory,amf::AMFContext *context,
                                        const wchar_t *codec,const wchar_t *property)
{
    amf::AMFComponentPtr encoder;
    if(factory->CreateComponent(context,codec,&encoder)!=AMF_OK || !encoder)return {};
    amf::AMFCapsPtr caps;
    if(encoder->GetCaps(&caps)!=AMF_OK || !caps)return {};
    amf_int64 count=0;
    if(caps->GetProperty(property,&count)!=AMF_OK || count<1 || count>64)return {};
    return static_cast<unsigned>(count);
}
EncoderCaps probe_caps(amf::AMFFactory *factory,IDXGIAdapter1 *adapter)
{
    if(!factory)return {};
    Microsoft::WRL::ComPtr<ID3D11Device> device;
    if(FAILED(D3D11CreateDevice(adapter,D3D_DRIVER_TYPE_UNKNOWN,nullptr,
                    D3D11_CREATE_DEVICE_VIDEO_SUPPORT,nullptr,0,D3D11_SDK_VERSION,
                    device.GetAddressOf(),nullptr,nullptr)))return {};
    amf::AMFContextPtr ctx;
    if(factory->CreateContext(&ctx)!=AMF_OK || !ctx)return {};
    if(ctx->InitDX11(device.Get(),amf::AMF_DX11_1)!=AMF_OK)return {};
    EncoderCaps result{
        query_instances(factory,ctx,AMFVideoEncoderVCE_AVC,AMF_VIDEO_ENCODER_CAP_NUM_OF_HW_INSTANCES),
        query_instances(factory,ctx,AMFVideoEncoder_HEVC,AMF_VIDEO_ENCODER_HEVC_CAP_NUM_OF_HW_INSTANCES)
    };
    ctx->Terminate();
    return result;
}
#endif
GpuInfo detect_gpu()
{
    GpuInfo result;
#ifdef _WIN32
    Microsoft::WRL::ComPtr<IDXGIFactory1> factory;
    if(FAILED(CreateDXGIFactory1(IID_PPV_ARGS(factory.GetAddressOf()))))return result;
    AmfLibrary amf;
    for(UINT i=0;;++i){
        Microsoft::WRL::ComPtr<IDXGIAdapter1> adapter;
        const HRESULT hr=factory->EnumAdapters1(i,adapter.GetAddressOf());
        if(hr==DXGI_ERROR_NOT_FOUND){result.complete=true;break;}
        if(FAILED(hr))break;
        DXGI_ADAPTER_DESC1 desc{};
        if(FAILED(adapter->GetDesc1(&desc)))return result;
        if(amd_adapter(desc.VendorId,(desc.Flags & DXGI_ADAPTER_FLAG_SOFTWARE)!=0)){
            result.amd.append(QString::fromWCharArray(desc.Description));
            result.caps.push_back(probe_caps(amf.factory,adapter.Get()));
        }
    }
#endif
    return result;
}
QString count_label(std::optional<unsigned> n)
{
    return n ? QString::number(*n) : tr("不明","Unknown");
}
QString gpu_label(const GpuInfo &gpu)
{
    if(!gpu.amd.isEmpty()){
        QStringList lines;
        for(qsizetype i=0;i<gpu.amd.size();++i){
            const auto &caps=gpu.caps[static_cast<size_t>(i)];
            lines.append(gpu.amd[i]+"\n"+
                tr("利用可能なエンコーダー数：H.264 %1 / HEVC %2","Available encoder instances: H.264 %1 / HEVC %2")
                   .arg(count_label(caps.avc),count_label(caps.hevc)));
        }
        if(gpu.vcn1_available()){
            lines.append(tr("VCN 1を選択できます（固定指定は実験的）。",
                            "VCN 1 is available (fixed assignment is experimental)."));
        }else{
            const bool single=std::any_of(gpu.caps.begin(),gpu.caps.end(),[](const EncoderCaps &caps){
                return caps.avc==1 || caps.hevc==1;
            });
            lines.append(single
                ? tr("VCN 1：利用不可（1基のみのエンコーダーが検出されました）。",
                     "VCN 1: unavailable (a codec reports only one encoder instance).")
                : tr("VCN 1：利用不可（2基以上の対応を確認できませんでした）。",
                     "VCN 1: unavailable (two or more instances could not be confirmed)."));
            if(gpu.amd.size()>1)
                lines.append(tr("複数GPUの場合、全AMD GPU・両コーデックで2基以上が必要です。",
                                "Multiple GPUs: both codecs must report at least two instances on every AMD GPU."));
        }
        return lines.join("\n");
    }
    if(gpu.complete)return tr("AMD GPUが検出されませんでした。VCN 1は選択できません。","No AMD GPU detected. VCN 1 is unavailable.");
    return tr("GPU情報を取得できませんでした。VCN 1は選択できません。","Could not retrieve GPU information. VCN 1 is unavailable.");
}
QString outcome_label(Outcome value)
{
    switch(value){
    case Outcome::Disabled:return tr("無効：設定を変更していません","Disabled: no settings changed");
    case Outcome::NoTargets:return tr("対象エンコーダーが見つかりませんでした","No matching encoders found");
    case Outcome::AllUpdated:return tr("設定の更新に成功しました","Settings updated successfully");
    case Outcome::Partial:return tr("一部のエンコーダーの設定を更新しました","Some encoder settings were updated");
    case Outcome::Skipped:return tr("対象エンコーダーの設定は変更されませんでした","No matching encoder settings were changed");
    case Outcome::Failed:return tr("設定の更新に失敗しました","Settings update failed");
    }
    return {};
}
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
struct Counts { unsigned found{},updated{},skipped{},failed{}; QStringList lines; std::optional<GpuInfo> gpu; };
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
        if(!c.gpu)c.gpu=detect_gpu();
        if(!mode_allowed(mode,c.gpu->vcn1_available())){
            ++c.skipped;
            note(c,LOG_WARNING,"Skipped: VCN 1 availability not confirmed; original settings preserved: "+identity);
            return true;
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
    last_time=QDateTime::currentDateTime().toString(Qt::ISODate);
    if(!config.enabled){
        report=last_time+"\n"+outcome_label(Outcome::Disabled);
        blog(LOG_INFO,"%s Disabled",tag);return;
    }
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
    report=last_time+"\n"+outcome_label(outcome(true,c.found,c.updated,c.skipped,c.failed))+
        "\n"+tr("検出：%1件","Encoders found: %1").arg(c.found)+
        "\n"+tr("更新成功：%1件","Successfully updated: %1").arg(c.updated)+
        "\n"+tr("スキップ：%1件","Skipped: %1").arg(c.skipped)+
        "\n"+tr("失敗：%1件","Failed: %1").arg(c.failed)+
        "\n"+tr("実際のVCN割り当ては、タスク マネージャーなどで確認してください。",
                    "Actual VCN assignment is not verified. Check Task Manager.")+
        "\n\n"+(c.gpu?gpu_label(*c.gpu)+"\n\n":QString{})+c.lines.join("\n\n");
    blog(LOG_INFO,"%s %s",tag,qPrintable(summary));
}
void open_dialog()
{
    auto *parent=static_cast<QWidget*>(obs_frontend_get_main_window());
    QDialog dlg(parent);
    dlg.setWindowTitle("OBS VCN Switch v1.0.0");
    dlg.setMinimumWidth(460);
    auto *layout=new QVBoxLayout(&dlg);
    auto *hint=new QLabel(tr("AMD H.264 / HEVC • Enhanced Broadcasting\n設定は次回の配信開始時に適用されます。","AMD H.264 / HEVC • Enhanced Broadcasting\nChanges take effect the next time you start streaming."),&dlg);
    hint->setWordWrap(true);layout->addWidget(hint);
    const auto gpu_info=detect_gpu();
    auto *gpu=new QLabel(gpu_label(gpu_info),&dlg);
    gpu->setWordWrap(true);layout->addWidget(gpu);
    auto *enable=new QCheckBox(tr("VCN Switchを有効にする","Enable VCN Switch"),&dlg);
    enable->setChecked(config.enabled);layout->addWidget(enable);
    auto *form=new QFormLayout;layout->addLayout(form);
    auto *preset=new QComboBox(&dlg);
    preset->addItem(tr("SmartAccess Video（自動分散）","SmartAccess Video (automatic assignment)"),0);
    preset->addItem(tr("VCN 0 固定（実験的）","VCN 0 (fixed, experimental)"),1);
    preset->addItem(tr("VCN 1 固定（実験的）","VCN 1 (fixed, experimental)"),2);
    const bool available=gpu_info.vcn1_available();
    if(!available){
        auto *model=qobject_cast<QStandardItemModel*>(preset->model());
        if(model && model->item(2))model->item(2)->setEnabled(false);
        preset->setItemText(2,tr("VCN 1（利用不可）","VCN 1 (unavailable)"));
    }
    auto selected=config.preset;
    if(!mode_allowed(selected,available)){
        selected=Mode::Auto;
        auto *warning=new QLabel(tr("保存済みのVCN 1は利用できません。OKを押すと自動分散に変更します。キャンセルすると保存設定はそのままですが、利用不可の間はVCN 1を適用しません。",
                                    "Saved VCN 1 is unavailable. OK saves automatic assignment instead. Cancel preserves settings, but VCN 1 will not be applied while unavailable."),&dlg);
        warning->setWordWrap(true);layout->addWidget(warning);
    }
    preset->setCurrentIndex(preset->findData(static_cast<int>(selected)));
    preset->setEnabled(config.enabled);
    form->addRow(tr("VCN割り当て","VCN assignment"),preset);
    QObject::connect(enable,&QCheckBox::toggled,preset,&QWidget::setEnabled);
    auto *details_button=new QPushButton(tr("最新の診断結果を表示","Show latest diagnostics"),&dlg);
    details_button->setCheckable(true);layout->addWidget(details_button);
    auto *details=new QPlainTextEdit(report.isEmpty()?tr("診断結果はまだありません。配信を開始すると表示されます。","No diagnostics yet. Start streaming to generate a report."):report,&dlg);
    details->setReadOnly(true);details->setVisible(false);layout->addWidget(details);
    QObject::connect(details_button,&QPushButton::toggled,&dlg,[&](bool show){details->setVisible(show);details_button->setText(show?tr("診断結果を閉じる","Hide diagnostics"):tr("最新の診断結果を表示","Show latest diagnostics"));dlg.adjustSize();});
    auto *copy=new QPushButton(tr("診断結果をコピー","Copy diagnostics"),&dlg);
    copy->setVisible(false);layout->addWidget(copy);
    QObject::connect(details_button,&QPushButton::toggled,copy,&QWidget::setVisible);
    QObject::connect(copy,&QPushButton::clicked,&dlg,[&]{
        QApplication::clipboard()->setText(QString("OBS VCN Switch v%1\nOBS %2\n").arg(QString::fromUtf8(version),QString::fromUtf8(obs_get_version_string()))+gpu->text()+"\n"+details->toPlainText());
    });
    auto *about=new QLabel(QString::fromUtf8("v%1 | <a href=\"https://x.com/namahamu1221\">なまはむ | namahamu1221</a>")
                              .arg(QString::fromUtf8(version)),&dlg);
    about->setTextFormat(Qt::RichText);
    about->setTextInteractionFlags(Qt::LinksAccessibleByMouse | Qt::LinksAccessibleByKeyboard);
    about->setOpenExternalLinks(true);
    about->setToolTip(tr("X（Twitter）のプロフィールを開く","Open X (Twitter) profile"));
    layout->addWidget(about);
    QObject::connect(details_button,&QPushButton::toggled,&dlg,[&](bool show){if(show)details->setPlainText(report.isEmpty()?tr("診断結果はまだありません。配信を開始すると表示されます。","No diagnostics yet. Start streaming to generate a report."):report);});
    auto *buttons=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel,&dlg);
    buttons->button(QDialogButtonBox::Ok)->setText(tr("OK","OK"));
    buttons->button(QDialogButtonBox::Cancel)->setText(tr("キャンセル","Cancel"));
    layout->addWidget(buttons);
    QObject::connect(buttons,&QDialogButtonBox::rejected,&dlg,&QDialog::reject);
    QObject::connect(buttons,&QDialogButtonBox::accepted,&dlg,[&]{
        Config next=config;
        next.enabled=enable->isChecked();
        next.preset=mode_from_int(preset->currentData().toInt(),false);
        if(!mode_allowed(next.preset,available))return;
        next.advanced=false;
        if(!save_config(next)){
            QMessageBox::warning(&dlg,tr("設定の保存に失敗しました","Unable to save settings"),tr("設定を保存できませんでした。再度お試しください。","The settings could not be saved. Please try again."));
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
