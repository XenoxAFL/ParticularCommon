# ParticularCommon

Gemeinsame Bausteine für alle Particular-Sound-Plugins (JUCE 8), damit die
Oberflächen einheitlich aussehen. Änderungen hier gelten nach dem nächsten
Build für jedes Plugin, das den Ordner einbindet.

Vorbild für den Look ist outSIDer: dunkle, gebürstete Metallflächen mit Schrauben,
orangener Akzent (`#e8954a`), schwarze Rahmen um Titel und Logo, Montserrat.
Der bunte Streifen unter der Kopfzeile ist das C64-Zeichen von outSIDer und gehört
nicht zum gemeinsamen Look.

## Inhalt

| Datei | Was drin ist |
|---|---|
| `include/ParticularStyle.h` | Farben, gebürstetes Metall (`drawMetalPanel`, `fillBrushed`, `brushedTexture`), Schrauben, Titel-/Logo-Rahmen (`drawBadge`), Vertiefungen (`drawRecess`) |
| `include/SegmentedControl.h` | Segment-Schalter für Choice-Parameter |
| `include/PresetBar.h` | Preset-Leiste |
| `Resources/` | Logo, Montserrat Medium/SemiBold/Bold (SIL Open Font License) |
| `ParticularCommon.cmake` | `particular_common_setup(<Plugin>)` |

## Einbinden

Im Plugin-CMakeLists nach `juce_add_plugin`:

```cmake
set(PARTICULAR_COMMON "${CMAKE_CURRENT_SOURCE_DIR}/../ParticularCommon" CACHE PATH "Path to ParticularCommon")
if(NOT EXISTS "${PARTICULAR_COMMON}/ParticularCommon.cmake")
    # z. B. beim GitHub-Build: von GitHub holen
    FetchContent_Declare(ParticularCommon
        GIT_REPOSITORY https://github.com/XenoxAFL/ParticularCommon.git
        GIT_TAG        main
        GIT_SHALLOW    TRUE
        SOURCE_SUBDIR  no-cmake-here)
    FetchContent_MakeAvailable(ParticularCommon)
    set(PARTICULAR_COMMON "${particularcommon_SOURCE_DIR}" CACHE PATH "Path to ParticularCommon" FORCE)
endif()
include("${PARTICULAR_COMMON}/ParticularCommon.cmake")
particular_common_setup(MeinPlugin)
```

Lokal liegt der Ordner neben den Plugins: `~/Builds/ParticularCommon`.

Nutzer: eCLIPse, Spectrum Analyzer.
