#include "niceui.h"
#include "app_html.h"
#include "appicon_png.h"

#include "esphome/components/button/button.h"
#include "esphome/components/select/select.h"
#include "esphome/components/switch/switch.h"
#include "esphome/components/web_server/web_server.h"
#include "esphome/components/web_server_base/web_server_base.h"
#include "esphome/components/web_server_idf/web_server_idf.h"
#include "esphome/core/application.h"
#include "esphome/core/log.h"

#include <string>

namespace esphome {
namespace niceui {

static const char *const TAG = "niceui";

namespace {

struct Page {
  const char *uri;
  const char *content_type;
  const char *text;
};

const Page PAGES[] = {
    {"/app", "text/html; charset=utf-8", APP_HTML},
    {"/manifest.json", "application/manifest+json", MANIFEST_JSON},
    {"/sw.js", "application/javascript; charset=utf-8", SW_JS},
};

const size_t PAGES_COUNT = sizeof(PAGES) / sizeof(PAGES[0]);

// Глобальный указатель на компонент для обработчика (он вне класса).
NiceUi *global_niceui = nullptr;  // NOLINT(cppcoreguidelines-avoid-non-const-global-variables)

class NiceUiHandler : public web_server_idf::AsyncWebHandler {
 public:
  bool canHandle(web_server_idf::AsyncWebServerRequest *request) const override {
    const bool is_get = request->method() == HTTP_GET;
    const bool is_post = request->method() == HTTP_POST;
    if (!is_get && !is_post)
      return false;
    char buf[web_server_idf::AsyncWebServerRequest::URL_BUF_SIZE];
    auto url = request->url_to(buf);
    if (is_post && url == "/appcmd")
      return true;
    if (!is_get)
      return false;
    for (size_t i = 0; i < PAGES_COUNT; i++) {
      if (url == PAGES[i].uri)
        return true;
    }
    return url == "/appicon.png";
  }

  void handleRequest(web_server_idf::AsyncWebServerRequest *request) override {
    char buf[web_server_idf::AsyncWebServerRequest::URL_BUF_SIZE];
    auto url = request->url_to(buf);
    if (url == "/appicon.png") {
      request->send(request->beginResponse(200, "image/png", APPICON_PNG, APPICON_PNG_SIZE));
      return;
    }
    // Команды управления: ставим в очередь и сразу отвечаем,
    // реальную работу делает главный цикл (NiceUi::loop).
    if (url == "/appcmd") {
      auto *nice = global_niceui;
      if (nice == nullptr) {
        request->send(503, "text/plain", "not ready");
        return;
      }
      const std::string field = request->arg("field");
      const std::string value = request->arg("value");
      if (field.empty() || value.empty()) {
        request->send(400, "text/plain", "field/value required");
        return;
      }
      nice->enqueue(field, value);
      request->send(200, "text/plain", "ok");
      return;
    }
    for (size_t i = 0; i < PAGES_COUNT; i++) {
      if (url == PAGES[i].uri) {
        request->send(200, PAGES[i].content_type, PAGES[i].text);
        return;
      }
    }
    request->send(404);
  }
};

}  // namespace

void NiceUi::setup() { global_niceui = this; }

void NiceUi::enqueue(const std::string &field, const std::string &value) {
  if (field == "intake") {
    this->pending_intake_.field = field;
    this->pending_intake_.value = value;
    this->pending_intake_.has = true;
  } else if (field == "boost") {
    this->pending_boost_.field = field;
    this->pending_boost_.value = value;
    this->pending_boost_.has = true;
  } else if (field == "sound") {
    this->pending_sound_.field = field;
    this->pending_sound_.value = value;
    this->pending_sound_.has = true;
  } else if (field == "reconnect") {
    this->pending_reconnect_.field = field;
    this->pending_reconnect_.value = value;
    this->pending_reconnect_.has = true;
  } else {
    this->pending_.field = field;
    this->pending_.value = value;
    this->pending_.has = true;
  }
}

void NiceUi::loop() {
  if (!this->registered_) {
    this->try_register_();
    return;
  }
  this->apply_pending_();
}

void NiceUi::try_register_() {
  auto *base = web_server_base::global_web_server_base;
  if (base == nullptr)
    return;
  auto *server = base->get_server();
  if (server == nullptr)
    return;
  server->addHandler(new NiceUiHandler());  // NOLINT(cppcoreguidelines-owning-memory)
  this->registered_ = true;
  ESP_LOGI(TAG, "UI registered: /app, /manifest.json, /sw.js, /appicon.png, /appcmd");
}

void NiceUi::apply_pending_() {
  if (this->climate_ == nullptr)
    return;
  if (this->pending_.has.exchange(false)) {
    const std::string field = this->pending_.field;
    const std::string value = this->pending_.value;
    auto call = this->climate_->make_call();
    if (field == "target_temperature") {
      call.set_target_temperature(strtof(value.c_str(), nullptr));
    } else if (field == "fan_mode") {
      call.set_fan_mode(value);
    } else if (field == "mode") {
      call.set_mode(value);
    } else {
      ESP_LOGW(TAG, "Unknown field: %s", field.c_str());
      return;
    }
    call.perform();
    ESP_LOGD(TAG, "Applied %s=%s", field.c_str(), value.c_str());
  }
  if (this->pending_intake_.has.exchange(false)) {
    // Забор воздуха — через select-компонент tion_air_intake
    for (auto *s : App.get_selects()) {
      if (s->get_name() == "Air Intake") {
        s->make_call().set_option(this->pending_intake_.value).perform();
        break;
      }
    }
  }
  if (this->pending_sound_.has.exchange(false)) {
    const bool on = this->pending_sound_.value == "on" || this->pending_sound_.value == "1";
    for (auto *s : App.get_switches()) {
      if (s->get_name() == "Buzzer") {
        if (on) {
          s->turn_on();
        } else {
          s->turn_off();
        }
        break;
      }
    }
  }
  if (this->pending_boost_.has.exchange(false)) {
    const bool on = this->pending_boost_.value == "on" || this->pending_boost_.value == "1";
    for (auto *s : App.get_switches()) {
      if (s->get_name() == "Boost") {
        if (on) {
          s->turn_on();
        } else {
          s->turn_off();
        }
        break;
      }
    }
  }
  if (this->pending_reconnect_.has.exchange(false)) {
    // Переподключение BLE: жмём шаблонную кнопку «BLE Reconnect»
    for (auto *b : App.get_buttons()) {
      if (b->get_name() == "BLE Reconnect") {
        b->press();
        ESP_LOGI(TAG, "BLE reconnect requested from /app");
        break;
      }
    }
  }
}

}  // namespace niceui
}  // namespace esphome
