#include "imgui.h"
#include <string>
#include <cstdio>
#include <algorithm>

class Calculator {
  private:
    bool m_IsVisible = false;
    float m_CurrentValue = 0.0f;
    float m_StoredValue = 0.0f;
    char m_Op = ' ';
    char m_DisplayBuffer[64] = "0";
    bool m_ResetDisplayOnNextKey = false;

    void AppendDigit(const char *digit) {
      if (m_ResetDisplayOnNextKey || std::string(m_DisplayBuffer) == "0") {
        snprintf(m_DisplayBuffer, sizeof(m_DisplayBuffer), "%s", digit);
        m_ResetDisplayOnNextKey = false;
      } else
      {
        std::strncat(m_DisplayBuffer, digit, sizeof(m_DisplayBuffer) - std::strlen(m_DisplayBuffer) - 1);
      }
    }

    void ApplyOperator(char op) {
      m_StoredValue = std::strtof(m_DisplayBuffer, nullptr);
      m_Op = op;
      m_ResetDisplayOnNextKey = true;
    }

    void CalculateResult() {
      m_CurrentValue = std::strtof(m_DisplayBuffer, nullptr);
      float result = 0.0f;
      switch (m_Op) {
        case '+':
          result = m_StoredValue + m_CurrentValue;
          break;
        case '-':
          result = m_StoredValue - m_CurrentValue;
          break;
        case '*':
          result = m_StoredValue * m_CurrentValue;
          break;
        case '/':
          result = (m_CurrentValue != 0.0f) ? m_StoredValue / m_CurrentValue : 0.0f;
          break;
        default:
          result = m_CurrentValue;
          break;
      }

      snprintf(m_DisplayBuffer, sizeof(m_DisplayBuffer), "%g", result);
      m_Op = ' ';
      m_ResetDisplayOnNextKey = true;
    }

  public:
    void SetVisible(bool visible) { m_IsVisible = visible; }
    bool IsVisible() const { return m_IsVisible; }

    void Draw() {
      if (!m_IsVisible)
        return;

      ImGui::SetNextWindowSize(ImVec2(260, 340), ImGuiCond_FirstUseEver);

      if (ImGui::Begin("Calculator", &m_IsVisible, ImGuiWindowFlags_NoScrollbar)) {
        ImGui::PushItemWidth(-1);
        ImGui::InputText("##Display", m_DisplayBuffer, sizeof(m_DisplayBuffer),
                        ImGuiInputTextFlags_ReadOnly | ImGuiInputTextFlags_CharsDecimal);
        ImGui::PopItemWidth();
        ImGui::Spacing();

        ImVec2 avail_size = ImGui::GetContentRegionAvail();
        ImGuiStyle &style = ImGui::GetStyle();

        // 4 Columns, 5 Rows
        float btn_width = (avail_size.x - (style.ItemSpacing.x * 3.0f)) / 4.0f;
        float btn_height = (avail_size.y - (style.ItemSpacing.y * 4.0f)) / 5.0f;

        btn_width = std::max(btn_width, 30.0f);
        btn_height = std::max(btn_height, 30.0f);

        // Row 1
        if (ImGui::Button("C", ImVec2(btn_width, btn_height))) {
          snprintf(m_DisplayBuffer, sizeof(m_DisplayBuffer), "0");
          m_Op = ' ';
        }

        ImGui::SameLine();
        if (ImGui::Button("/", ImVec2(btn_width, btn_height)))
          ApplyOperator('/');
        ImGui::SameLine();
        if (ImGui::Button("*", ImVec2(btn_width, btn_height)))
          ApplyOperator('*');
        ImGui::SameLine();
        if (ImGui::Button("-", ImVec2(btn_width, btn_height)))
          ApplyOperator('-');

        // Row 2
        if (ImGui::Button("7", ImVec2(btn_width, btn_height)))
          AppendDigit("7");
        ImGui::SameLine();
        if (ImGui::Button("8", ImVec2(btn_width, btn_height)))
          AppendDigit("8");
        ImGui::SameLine();
        if (ImGui::Button("9", ImVec2(btn_width, btn_height)))
          AppendDigit("9");
        ImGui::SameLine();
        if (ImGui::Button("+", ImVec2(btn_width, btn_height)))
          ApplyOperator('+');

        // Row 3
        if (ImGui::Button("4", ImVec2(btn_width, btn_height)))
          AppendDigit("4");
        ImGui::SameLine();
        if (ImGui::Button("5", ImVec2(btn_width, btn_height)))
          AppendDigit("5");
        ImGui::SameLine();
        if (ImGui::Button("6", ImVec2(btn_width, btn_height)))
          AppendDigit("6");

        // Row 4 & 5
        ImGui::BeginGroup();
        if (ImGui::Button("1", ImVec2(btn_width, btn_height)))
          AppendDigit("1");
        ImGui::SameLine();
        if (ImGui::Button("2", ImVec2(btn_width, btn_height)))
          AppendDigit("2");
        ImGui::SameLine();
        if (ImGui::Button("3", ImVec2(btn_width, btn_height)))
          AppendDigit("3");

        float double_btn_width = (btn_width * 2.0f) + style.ItemSpacing.x;
        if (ImGui::Button("0", ImVec2(double_btn_width, btn_height)))
          AppendDigit("0");
        ImGui::SameLine();
        if (ImGui::Button(".", ImVec2(btn_width, btn_height)))
          AppendDigit(".");
        ImGui::EndGroup();

        ImGui::SameLine();
        float double_btn_height = (btn_height * 2.0f) + style.ItemSpacing.y;
        if (ImGui::Button("=", ImVec2(btn_width, double_btn_height)))
          CalculateResult();
      }

      ImGui::End();
    }
};

static Calculator calculator;
bool IsCalculatorVisible() { return calculator.IsVisible(); }
void TriggerCalculator(bool visible) { calculator.SetVisible(visible); }
void DrawCalculator() { calculator.Draw(); }
