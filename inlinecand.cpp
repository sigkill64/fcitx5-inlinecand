#include <fcitx/addonfactory.h>
#include <fcitx/addoninstance.h>
#include <fcitx/addonmanager.h>
#include <fcitx/candidatelist.h>
#include <fcitx/event.h>
#include <fcitx/inputcontext.h>
#include <fcitx/inputpanel.h>
#include <fcitx/instance.h>
#include <fcitx/userinterface.h>

using namespace fcitx;

class InlineCand : public AddonInstance {
public:
    InlineCand(Instance *instance) {
        watcher_ = instance->watchEvent(
            EventType::InputContextUpdateUI, EventWatcherPhase::PostInputMethod,
            [](Event &e) {
                auto &ev = static_cast<InputContextUpdateUIEvent &>(e);
                if (ev.component() != UserInterfaceComponent::InputPanel) return;
                auto *ic = ev.inputContext();
                auto &panel = ic->inputPanel();
                auto list = panel.candidateList();
                if (!list || list->empty()) return;

                auto base = panel.preedit().toString();
                if (base.empty()) base = panel.clientPreedit().toString();
                // 避免重复追加
                if (auto p = base.find("  ["); p != std::string::npos) base.erase(p);

                std::string cands = "  [";
                for (int i = 0; i < list->size(); i++) {
                    bool sel = i == list->cursorIndex();
                    if (i) cands += " ";
                    if (sel) cands += "<";
                    cands += list->label(i).toString();
                    cands += list->candidate(i).text().toString();
                    if (sel) cands += ">";
                }
                cands += "]";

                Text text;
                text.append(base, TextFormatFlag::Underline);
                text.append(cands);
                text.setCursor(base.size());
                panel.setClientPreedit(text);
                ic->updatePreedit();
            });
    }

private:
    std::unique_ptr<HandlerTableEntry<EventHandler>> watcher_;
};

class InlineCandFactory : public AddonFactory {
    AddonInstance *create(AddonManager *manager) override {
        return new InlineCand(manager->instance());
    }
};

FCITX_ADDON_FACTORY(InlineCandFactory)
