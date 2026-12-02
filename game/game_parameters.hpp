#pragma once

// Shared game constants in the Parameters form taught in SET09121 Space Invaders 2.
// https://edinburgh-napier.github.io/set09121/spaceinvaders2.html
struct Parameters
{
    static constexpr const char* window_title = "Rune Siege";
    static constexpr float screen_width = 1920;
    static constexpr float screen_height = 1080;
    static constexpr unsigned default_window_width = 1280;
    static constexpr unsigned default_window_height = 720;
    static constexpr unsigned frame_limit = 60;

    // Use an eight-pixel grid for the screen margins, gaps and label heights.
    static constexpr float layout_unit = 8;
    static constexpr float screen_margin = 8 * layout_unit;
    static constexpr float panel_gap = 2 * layout_unit;
    static constexpr float panel_padding = 3 * layout_unit;
    static constexpr float label_height = 8 * layout_unit;
    static constexpr float info_width = 512;
    static constexpr float info_height = 560;
    static constexpr unsigned small_text_size = 24;
    static constexpr unsigned label_text_size = 32;
    static constexpr unsigned heading_text_size = 40;

    static constexpr int board_size = 3;
    static constexpr float spike_reference_size = 112;
    static constexpr float card_size = 144;
    static constexpr float card_gap = 5 * layout_unit;
    static constexpr float card_spike_depth = 12;
    static constexpr int max_spikes = 7;
    static constexpr float content_top = screen_margin + label_height + panel_gap;
    static constexpr float board_grid_size = board_size * card_size + (board_size - 1) * card_gap;
    static constexpr float board_panel_size = board_grid_size + 2 * panel_padding;
    static constexpr float hand_top = screen_height - screen_margin - card_size;
    static constexpr float hand_label_top = hand_top - label_height - 2 * panel_gap;
    static constexpr int hand_size = 9;
    static constexpr int legendary_limit = 2;
    static constexpr float step_delay = 0.25f;
    static constexpr float move_error_seconds = 1.8f;
};
