#include <iostream>
#include <map>
#include <regex>
#include <string>

class TemplateEngine {
 private:
  std::map<std::string, std::string> variables;

 public:
  void set_variable(const std::string& name, const std::string& value) {
    variables[name] = value;
  }

  std::string render(const std::string& template_text) {
    std::string result = template_text;
    size_t pos = 0;

    while ((pos = result.find("{{", pos)) != std::string::npos) {
      size_t end_pos = result.find("}}", pos);
      if (end_pos == std::string::npos) break;

      size_t var_start = pos + 2;
      size_t var_length = end_pos - var_start;
      std::string var_name = result.substr(var_start, var_length);

      // Trim whitespace
      var_name.erase(0, var_name.find_first_not_of(" \t"));
      var_name.erase(var_name.find_last_not_of(" \t") + 1);

      std::string replacement = "";
      if (variables.find(var_name) != variables.end()) {
        replacement = variables[var_name];
      }

      result.replace(pos, end_pos - pos + 2, replacement);
      pos += replacement.length();
    }

    return result;
  }

  std::string render_with_conditionals(const std::string& template_text) {
    std::string result = template_text;

    // Handle {{#if variable}}...{{/if}}
    size_t pos = 0;
    while ((pos = result.find("{{#if ", pos)) != std::string::npos) {
      size_t var_end = result.find("}}", pos);
      if (var_end == std::string::npos) break;

      std::string var_name = result.substr(pos + 6, var_end - (pos + 6));
      var_name.erase(0, var_name.find_first_not_of(" \t"));
      var_name.erase(var_name.find_last_not_of(" \t") + 1);

      size_t content_start = var_end + 2;
      size_t end_tag = result.find("{{/if}}", content_start);
      if (end_tag == std::string::npos) break;

      std::string content =
          result.substr(content_start, end_tag - content_start);

      bool show_content = false;
      if (variables.find(var_name) != variables.end() &&
          !variables[var_name].empty()) {
        show_content = true;
      }

      if (show_content) {
        result.replace(pos, end_tag - pos + 7, content);
      } else {
        result.replace(pos, end_tag - pos + 7, "");
      }
    }

    // Handle {{#unless variable}}...{{/unless}}
    pos = 0;
    while ((pos = result.find("{{#unless ", pos)) != std::string::npos) {
      size_t var_end = result.find("}}", pos);
      if (var_end == std::string::npos) break;

      std::string var_name = result.substr(pos + 10, var_end - (pos + 10));
      var_name.erase(0, var_name.find_first_not_of(" \t"));
      var_name.erase(var_name.find_last_not_of(" \t") + 1);

      size_t content_start = var_end + 2;
      size_t end_tag = result.find("{{/unless}}", content_start);
      if (end_tag == std::string::npos) break;

      std::string content =
          result.substr(content_start, end_tag - content_start);

      bool show_content = false;
      if (variables.find(var_name) == variables.end() ||
          variables[var_name].empty()) {
        show_content = true;
      }

      if (show_content) {
        result.replace(pos, end_tag - pos + 11, content);
      } else {
        result.replace(pos, end_tag - pos + 11, "");
      }
    }

    // Apply variable substitution after conditionals
    return render(result);
  }
};

int main() {
  TemplateEngine engine;
  engine.set_variable("name", "Alice");
  engine.set_variable("age", "25");
  engine.set_variable("city", "New York");

  std::string basic_template =
      "Hello {{name}}! You are {{age}} years old and live in {{city}}.";
  std::cout << engine.render(basic_template) << std::endl;

  std::string conditional_template =
      "Welcome {{name}}! "
      "{{#if age}}You are {{age}} years old. {{/if}}"
      "{{#unless phone}}Please provide your phone number. {{/unless}}";

  std::cout << engine.render_with_conditionals(conditional_template)
            << std::endl;

  return 0;
}