#ifndef BIBLIOTHEKSVERWALTUNG_COLORS_HPP
#define BIBLIOTHEKSVERWALTUNG_COLORS_HPP

// Farben aus der Spec "desktop-ui", Abschnitt "Farben". Einzige Stelle mit Farbwerten.
namespace bib::app::colors {
    inline constexpr auto window = "#E9ECF1";
    inline constexpr auto surface = "#FFFFFF";
    inline constexpr auto text = "#1D2330";
    inline constexpr auto secondaryText = "#4A5466";
    inline constexpr auto captionText = "#5A6474";
    inline constexpr auto border = "#D5D9E0";
    inline constexpr auto controlBorder = "#C5CCD6";
    inline constexpr auto controlHover = "#F1F4F8";
    inline constexpr auto mutedSurface = "#F3F5F8";
    inline constexpr auto rowLine = "#EBEEF2";
    inline constexpr auto selectedRow = "#E6F0FA";

    inline constexpr auto navigation = "#F7F8FA";
    inline constexpr auto navigationText = "#2B3341";
    inline constexpr auto navigationHover = "#E4E9F0";
    inline constexpr auto navigationSelected = "#DCE8F5";
    inline constexpr auto navigationSelectedText = "#164F80";

    inline constexpr auto statusBar = "#DDE2EA";
    inline constexpr auto statusBarText = "#3A4352";
    inline constexpr auto statusBarBorder = "#C9D0DA";

    inline constexpr auto primary = "#1F6FB2";
    inline constexpr auto primaryHover = "#16548A";
    inline constexpr auto primaryDisabled = "#C9D0DA";
    inline constexpr auto danger = "#B42318";
    inline constexpr auto dangerHover = "#912018";
    inline constexpr auto dangerBorder = "#E3B1AB";
    inline constexpr auto invalidField = "#FFF8F7";
    inline constexpr auto errorText = "#A4201A";

    inline constexpr auto available = "#E3F3E8";
    inline constexpr auto availableText = "#1E6B3D";
    inline constexpr auto lent = "#FDF1D8";
    inline constexpr auto lentText = "#7A4F00";
    inline constexpr auto returned = "#E6F0FA";
    inline constexpr auto returnedText = "#164F80";
    inline constexpr auto noticeText = "#5C3B00";
    inline constexpr auto preview = "#F6F8FB";
    inline constexpr auto previewBorder = "#E1E5EB";

    // Runde Flächen hinter den Symbolen der Meldungen.
    inline constexpr auto warningIcon = "#9A5B00";
    inline constexpr auto errorIconSurface = "#FDE7E5";
}

#endif //BIBLIOTHEKSVERWALTUNG_COLORS_HPP
