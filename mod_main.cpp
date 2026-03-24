
#include <windows.h>
#include <fstream>
#include <streambuf>

#include "include/imgui.h"
#include "include/api.h"
#include "include/mod_main.h"
#include "include/global_variables.h"
#include "TextEditor.h"
#include <thread>
#include "LUA/LuaHandler.cpp"
#include "libcod.h" // IMPORTANT - for mirrai LUA library to function, an essential part of all LUA scripts.

namespace gv = GlobalVariables;

void GetModInfo(ModInfo& info) {
    info.author = MOD_AUTHOR;
    info.name = MOD_NAME;
    info.description = MOD_DESCRIPTION;
    info.version = MOD_VERSION;
} 
TextEditor editor; // for lua scripting frame
auto lang = TextEditor::LanguageDefinition::Lua();

void SetupEditor() {
    printf("Setting up Lua scripting editor...\n");

    // --- Setup Lua language definition for ImGuiColorTextEdit ---
    TextEditor::LanguageDefinition lang = TextEditor::LanguageDefinition::Lua();

    // --- Preprocessor / Meta identifiers ---
    struct PreprocEntry {
        const char* name;
        const char* value;
    };

    static PreprocEntry preproc[] = {
        { "and", "__index" }, { "break", "__newindex" }, { "do", "__mode" },
        { "else", "__add" }, { "elseif", "__sub" }, { "end", "__mul" },
        { "false", "__div" }, { "for", "__mod" }, { "function", "__pow" },
        // Add more as needed
    };

    for (const auto& entry : preproc)
    {
        TextEditor::Identifier id;
        id.mDeclaration = entry.value;
        lang.mPreprocIdentifiers.insert({ entry.name, id });
    }

    // --- Standard Lua functions ---
    struct IdentifierEntry {
        const char* name;
        const char* decl;
    };

    static IdentifierEntry identifiers[] = {
        { "print", "MIRRAI" }, { "pairs", "MIRRAI" }, { "ipairs", "MIRRAI" },
        { "next", "MIRRAI" }, { "tonumber", "MIRRAI" }, { "tostring", "MIRRAI" },
        { "type", "MIRRAI" }, { "error", "MIRRAI" }, { "pcall", "MIRRAI" },
        { "xpcall", "MIRRAI" },
        // Add more functions if needed
    };

    for (const auto& entry : identifiers)
    {
        TextEditor::Identifier id;
        id.mDeclaration = entry.decl;
        lang.mIdentifiers.insert({ entry.name, id });
    }

    // --- Set the language definition ---
    editor.SetLanguageDefinition(lang);

    // --- Error markers (optional) ---
    TextEditor::ErrorMarkers markers;
    markers[6] = "Example error here:\nInclude file not found: \"TextEditor.h\"";
    markers[41] = "Another example error";
    editor.SetErrorMarkers(markers);

    editor.SetShowWhitespaces(false);
    // --- Initial text ---
    editor.SetText(R"(-- MirraiMod Lua Scripting Example
)");
}
void SetupStyle() {
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigWindowsMoveFromTitleBarOnly = true;

    ImGuiStyle* style = &ImGui::GetStyle();
    style->WindowBorderSize = 2;
    style->FrameBorderSize = 1;
    style->ChildBorderSize = 1;
    style->TabBorderSize = 1;

    style->WindowRounding = 0;
    style->ChildRounding = 0;
    style->FrameRounding = 0;
    style->GrabRounding = 0;
    style->PopupRounding = 0;
    style->ScrollbarRounding = 0;
    style->TabRounding = 0;

    style->ScrollbarSize = 3;
    style->TabBarBorderSize = 1;
    style->WindowPadding = ImVec2(9, 9);
    style->FramePadding = ImVec2(7, 4);
    style->ItemSpacing = ImVec2(12, 4);
    style->ItemInnerSpacing = ImVec2(4, 4);
    style->GrabMinSize = 14;
    style->WindowMenuButtonPosition = ImGuiDir_Right;

    ImVec4* colors = style->Colors;
    colors[ImGuiCol_Text] = ImColor(240, 232, 218);
    colors[ImGuiCol_TextDisabled] = ImColor(110, 102, 89);
    colors[ImGuiCol_WindowBg] = ImVec4(0.02f, 0.02f, 0.02f, 1.00f);
    colors[ImGuiCol_ChildBg] = ImVec4(0.06f, 0.06f, 0.06f, 1.00f);
    colors[ImGuiCol_PopupBg] = ImVec4(0.06f, 0.06f, 0.06f, 1.00f);
    colors[ImGuiCol_Border] = ImVec4(0.15f, 0.15f, 0.15f, 1.00f);
    colors[ImGuiCol_BorderShadow] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
    colors[ImGuiCol_FrameBg] = ImVec4(0.04f, 0.04f, 0.04f, 1.00f);
    colors[ImGuiCol_FrameBgHovered] = ImVec4(0.05f, 0.05f, 0.05f, 1.00f);
    colors[ImGuiCol_FrameBgActive] = ImVec4(0.09f, 0.09f, 0.09f, 1.00f);
    colors[ImGuiCol_TitleBg] = ImVec4(0.09f, 0.09f, 0.09f, 1.00f);
    colors[ImGuiCol_TitleBgActive] = ImVec4(0.09f, 0.09f, 0.09f, 1.00f);
    colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.00f, 0.00f, 0.00f, 0.51f);
    colors[ImGuiCol_MenuBarBg] = ImVec4(0.04f, 0.04f, 0.04f, 1.00f);
    colors[ImGuiCol_ScrollbarBg] = ImVec4(0.02f, 0.02f, 0.02f, 0.53f);
    colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.10f, 0.10f, 0.10f, 1.00f);
    colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.15f, 0.15f, 0.15f, 1.00f);
    colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.18f, 0.18f, 0.18f, 1.00f);
    colors[ImGuiCol_CheckMark] = ImVec4(0.85f, 0.98f, 0.85f, 1.00f);
    colors[ImGuiCol_SliderGrab] = ImVec4(0.85f, 0.98f, 0.85f, 1.00f);
    colors[ImGuiCol_SliderGrabActive] = ImVec4(0.69f, 0.79f, 0.69f, 1.00f);
    colors[ImGuiCol_Button] = ImVec4(0.05f, 0.05f, 0.05f, 1.00f);
    colors[ImGuiCol_ButtonHovered] = ImVec4(0.06f, 0.06f, 0.06f, 1.00f);
    colors[ImGuiCol_ButtonActive] = ImVec4(0.06f, 0.06f, 0.06f, 1.00f);
    colors[ImGuiCol_Header] = ImVec4(0.06f, 0.06f, 0.06f, 1.00f);
    colors[ImGuiCol_HeaderHovered] = ImVec4(0.10f, 0.10f, 0.10f, 1.00f);
    colors[ImGuiCol_HeaderActive] = ImVec4(0.12f, 0.12f, 0.12f, 1.00f);
    colors[ImGuiCol_Separator] = ImVec4(0.07f, 0.07f, 0.07f, 1.00f);
    colors[ImGuiCol_SeparatorHovered] = ImVec4(0.05f, 0.05f, 0.05f, 1.00f);
    colors[ImGuiCol_SeparatorActive] = ImVec4(0.05f, 0.05f, 0.05f, 1.00f);
    colors[ImGuiCol_ResizeGrip] = ImVec4(0.05f, 0.05f, 0.05f, 1.00f);
    colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.05f, 0.05f, 0.05f, 1.00f);
    colors[ImGuiCol_ResizeGripActive] = ImVec4(0.05f, 0.05f, 0.05f, 1.00f);
    colors[ImGuiCol_TabHovered] = ImVec4(0.14f, 0.14f, 0.14f, 1.00f);
    colors[ImGuiCol_Tab] = ImVec4(0.08f, 0.08f, 0.08f, 1.00f);
    colors[ImGuiCol_PlotLines] = ImVec4(0.61f, 0.61f, 0.61f, 1.00f);
    colors[ImGuiCol_PlotLinesHovered] = ImVec4(1.00f, 0.43f, 0.35f, 1.00f);
    colors[ImGuiCol_PlotHistogram] = ImVec4(0.90f, 0.70f, 0.00f, 1.00f);
    colors[ImGuiCol_PlotHistogramHovered] = ImVec4(1.00f, 0.60f, 0.00f, 1.00f);
    colors[ImGuiCol_TableHeaderBg] = ImVec4(0.19f, 0.19f, 0.20f, 1.00f);
    colors[ImGuiCol_TableBorderStrong] = ImVec4(0.31f, 0.31f, 0.35f, 1.00f);
    colors[ImGuiCol_TableBorderLight] = ImVec4(0.23f, 0.23f, 0.25f, 1.00f);
    colors[ImGuiCol_TableRowBg] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
    colors[ImGuiCol_TableRowBgAlt] = ImVec4(1.00f, 1.00f, 1.00f, 0.06f);
    colors[ImGuiCol_TextSelectedBg] = ImVec4(0.77f, 0.85f, 0.77f, 1.00f);
    colors[ImGuiCol_DragDropTarget] = ImVec4(1.00f, 1.00f, 0.00f, 0.90f);
    colors[ImGuiCol_NavWindowingHighlight] = ImVec4(1.00f, 1.00f, 1.00f, 0.70f);
    colors[ImGuiCol_NavWindowingDimBg] = ImVec4(0.80f, 0.80f, 0.80f, 0.20f);
    colors[ImGuiCol_ModalWindowDimBg] = ImVec4(0.80f, 0.80f, 0.80f, 0.35f);
}

void Start() {
	if (!&ModApi::Instance()) {
		printf("[Aurora] Failed to create ModApi instance!\n");
		return;
	}
    ModApi::Instance().InitSkyBase();

	printf("[Aurora] gamePtr: 0x%p\n", (void*)(gv::gamePtr));
    
	// print static addresses (ones already set in global_variables.cpp, this gets patternscanned and disgarded)
	printf("[Aurora] internal - lua_loadstringPtr: 0x%p\n", (void*)(gv::lua_loadstringPtr));
	printf("[Aurora] internal - lua_state: 0x%p\n", (void*)(gv::ICaptureLuaStatePtr));

	gv::PatternScanForVariables();
    if (!ModApi::Instance().Hook(gv::ICaptureLuaStatePtr, LH::hk_LuaState, (void**)LH::g_RegisterBinds_Original)) {
		printf("[Aurora] Failed to hook lua_state at: 0x%p\n", (void*)gv::ICaptureLuaStatePtr);
		Sleep(2000);
        return;
	}
	//LH::SetLUAState(gv::ICaptureLuaStatePtr); // set the lua_State for LuaHandler

    SetupEditor();
}

void onEnable() {
	LH::ExecuteLuaScript(libcode); // initialize lua environment
    SetupStyle();
}

void onDisable() {

}


#include <filesystem>
#include <shlobj.h> // For SHGetFolderPath

void SaveScriptToDocuments(const std::string& fileName, const std::string& content) 
{
    char documentsPath[MAX_PATH];
    if (SUCCEEDED(SHGetFolderPath(nullptr, CSIDL_PERSONAL, nullptr, SHGFP_TYPE_CURRENT, documentsPath))) {
        std::filesystem::path savePath = std::filesystem::path(documentsPath) / "MirraiMod" / fileName;

        // Ensure the directory exists
        std::filesystem::create_directories(savePath.parent_path());

        // Write the content to the file
        std::ofstream outFile(savePath);
        if (outFile.is_open()) {
            outFile << content;
            outFile.close();
            printf("[Aurora] Script saved to: %s\n", savePath.string().c_str());
        }
        else printf("[Aurora] ERROR: Failed to open file for writing: %s\n", savePath.string().c_str());
    }
    else printf("[Aurora] ERROR: Failed to retrieve Documents folder path.\n");
}

bool window_open = true;
void Render() {
	ImGui::SetWindowPos(ImVec2(10, 10), ImGuiCond_FirstUseEver);
	ImGui::SetNextWindowSize(ImVec2(800, 650), ImGuiCond_FirstUseEver);

    auto cpos = editor.GetCursorPosition();

    if(ImGui::Begin(MOD_NAME, &window_open, ImGuiWindowFlags_MenuBar | ImGuiWindowFlags_HorizontalScrollbar)) {
        if (ImGui::BeginMenuBar())
        {
            if (ImGui::BeginMenu("File"))
            {
                if (ImGui::MenuItem("Save"))
                {
                    auto textToSave = editor.GetText();
					SaveScriptToDocuments("Script-1", textToSave);
                }
                if (ImGui::MenuItem("Load")) 
                {
                    char documentsPath[MAX_PATH];
                    if (SUCCEEDED(SHGetFolderPath(nullptr, CSIDL_PERSONAL, nullptr, SHGFP_TYPE_CURRENT, documentsPath))) 
                    {
                        std::filesystem::path loadPath = std::filesystem::path(documentsPath) / "MirraiMod" / "Script-1";
                        std::ifstream inFile(loadPath);
                        if (inFile.is_open()) 
                        {
                            std::string fileContent((std::istreambuf_iterator<char>(inFile)), std::istreambuf_iterator<char>());
                            editor.SetText(fileContent);
                            inFile.close();
                            printf("[MirraiMod] Script loaded from: %s\n", loadPath.string().c_str());
                        }
                    }
                }
				if (ImGui::MenuItem("New"))
				{
					editor.SetText("");
				}
                ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("Edit"))
            {
                bool ro = editor.IsReadOnly();
                if (ImGui::MenuItem("Read-only mode", nullptr, &ro))
                    editor.SetReadOnly(ro);
                ImGui::Separator();

                if (ImGui::MenuItem("Undo", "ALT-Backspace", nullptr, !ro && editor.CanUndo()))
                    editor.Undo();
                if (ImGui::MenuItem("Redo", "Ctrl-Y", nullptr, !ro && editor.CanRedo()))
                    editor.Redo();

                ImGui::Separator();

                if (ImGui::MenuItem("Copy", "Ctrl-C", nullptr, editor.HasSelection()))
                    editor.Copy();
                if (ImGui::MenuItem("Cut", "Ctrl-X", nullptr, !ro && editor.HasSelection()))
                    editor.Cut();
                if (ImGui::MenuItem("Delete", "Del", nullptr, !ro && editor.HasSelection()))
                    editor.Delete();
                if (ImGui::MenuItem("Paste", "Ctrl-V", nullptr, !ro && ImGui::GetClipboardText() != nullptr))
                    editor.Paste();

                ImGui::Separator();

                if (ImGui::MenuItem("Select all", nullptr, nullptr))
                    editor.SetSelection(TextEditor::Coordinates(), TextEditor::Coordinates(editor.GetTotalLines(), 0));

                ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("View"))
            {
                if (ImGui::MenuItem("Dark palette"))
                    editor.SetPalette(TextEditor::GetDarkPalette());
                if (ImGui::MenuItem("Light palette"))
                    editor.SetPalette(TextEditor::GetLightPalette());
                if (ImGui::MenuItem("Retro blue palette"))
                    editor.SetPalette(TextEditor::GetRetroBluePalette());
                ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("Extensions")) {
                ImGui::MenuItem("test");
                ImGui::EndMenu();
            }

            ImGui::SetCursorPosX(ImGui::GetWindowWidth() - 50);
            if (ImGui::MenuItem("[>]")) {
                auto script = editor.GetText();
				LH::ExecuteLuaScript(script); // execute asynchronously to avoid blocking
            }
            ImGui::EndMenuBar();
        }
        ImGui::Text("%6d/%-6d %6d lines  | %s | %s | %s | ptr: 0x%p", cpos.mLine + 1, cpos.mColumn + 1, editor.GetTotalLines(),
            editor.IsOverwrite() ? "OVR" : "INS",
            editor.CanUndo() ? "*" : "x",
            editor.GetLanguageDefinition().mName.c_str(), gv::lua_loadstringPtr);

        editor.Render("LUA Editor");

        /*ImGui::Text("gamePtr: 0x%p", gv::gamePtr);
        ImGui::Text("lua_loadstringPtr: 0x%p", (void*)gv::lua_loadstringPtr);
		ImGui::Text("CAPTURE_Sub1C7F50Ptr: 0x%p", (void*)gv::CAPTURE_Sub1C7F50Ptr);*/

        ImGui::End();
    }
}