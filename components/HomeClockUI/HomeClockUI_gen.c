/**
 * @file HomeClockUI_gen.c
 */

/*********************
 *      INCLUDES
 *********************/

#include "HomeClockUI_gen.h"

#if LV_USE_XML
#include "widgets/milk_time_row/milk_time_row_private_gen.h"
#include "widgets/weather_card/weather_card_private_gen.h"
#endif /* LV_USE_XML */

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

/**********************
 *  STATIC VARIABLES
 **********************/

/*----------------
 * Translations
 *----------------*/

/**********************
 *  GLOBAL VARIABLES
 **********************/

/*--------------------
 *  Permanent screens
 *-------------------*/

/*----------------
 * Global styles
 *----------------*/

lv_style_t style_default_container;

/*----------------
 * Fonts
 *----------------*/

lv_font_t * font_16;
extern uint8_t Roboto_Medium_ttf_data[];
extern size_t Roboto_Medium_ttf_data_size;
lv_font_t * font_20;
lv_font_t * font_24;
lv_font_t * font_30;
lv_font_t * font_60;

/*----------------
 * Images
 *----------------*/

const void * ic_01;
extern const void * ic_01_data;
const void * ic_02;
extern const void * ic_02_data;
const void * ic_03;
extern const void * ic_03_data;
const void * ic_09;
extern const void * ic_09_data;
const void * ic_10;
extern const void * ic_10_data;
const void * ic_11;
extern const void * ic_11_data;
const void * ic_13;
extern const void * ic_13_data;
const void * ic_50;
extern const void * ic_50_data;
const void * ic_pediatrics;
extern const void * ic_pediatrics_data;
const void * yeye;
extern const void * yeye_data;

/*----------------
 * Subjects
 *----------------*/

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void HomeClockUI_init_gen(const char * asset_path)
{
    char buf[256];

    /*----------------
     * Global styles
     *----------------*/

    static bool style_inited = false;

    if (!style_inited) {
        lv_style_init(&style_default_container);
        lv_style_set_width(&style_default_container, LV_SIZE_CONTENT);
        lv_style_set_height(&style_default_container, LV_SIZE_CONTENT);
        lv_style_set_border_opa(&style_default_container, 0);
        lv_style_set_bg_opa(&style_default_container, 0);
        lv_style_set_shadow_opa(&style_default_container, 0);
        lv_style_set_pad_all(&style_default_container, 0);
        lv_style_set_flex_cross_place(&style_default_container, LV_FLEX_ALIGN_CENTER);

        style_inited = true;
    }

    /*----------------
     * Fonts
     *----------------*/

    /* create tiny ttf font 'font_16' from C array */
    font_16 = lv_tiny_ttf_create_data(Roboto_Medium_ttf_data, Roboto_Medium_ttf_data_size, 16);
    /* create tiny ttf font 'font_20' from C array */
    font_20 = lv_tiny_ttf_create_data(Roboto_Medium_ttf_data, Roboto_Medium_ttf_data_size, 20);
    /* create tiny ttf font 'font_24' from C array */
    font_24 = lv_tiny_ttf_create_data(Roboto_Medium_ttf_data, Roboto_Medium_ttf_data_size, 24);
    /* create tiny ttf font 'font_30' from C array */
    font_30 = lv_tiny_ttf_create_data(Roboto_Medium_ttf_data, Roboto_Medium_ttf_data_size, 40);
    /* create tiny ttf font 'font_60' from C array */
    font_60 = lv_tiny_ttf_create_data(Roboto_Medium_ttf_data, Roboto_Medium_ttf_data_size, 60);


    /*----------------
     * Images
     *----------------*/
    ic_01 = &ic_01_data;
    ic_02 = &ic_02_data;
    ic_03 = &ic_03_data;
    ic_09 = &ic_09_data;
    ic_10 = &ic_10_data;
    ic_11 = &ic_11_data;
    ic_13 = &ic_13_data;
    ic_50 = &ic_50_data;
    ic_pediatrics = &ic_pediatrics_data;
    yeye = &yeye_data;

    /*----------------
     * Subjects
     *----------------*/
    /*----------------
     * Translations
     *----------------*/

#if LV_USE_XML
    /* Register widgets */
    milk_time_row_register();
    weather_card_register();

    /* Register fonts */
    lv_xml_register_font(NULL, "font_16", font_16);
    lv_xml_register_font(NULL, "font_20", font_20);
    lv_xml_register_font(NULL, "font_24", font_24);
    lv_xml_register_font(NULL, "font_30", font_30);
    lv_xml_register_font(NULL, "font_60", font_60);

    /* Register subjects */

    /* Register callbacks */
#endif

    /* Register all the global assets so that they won't be created again when globals.xml is parsed.
     * While running in the editor skip this step to update the preview when the XML changes */
#if LV_USE_XML && !defined(LV_EDITOR_PREVIEW)
    /* Register images */
    lv_xml_register_image(NULL, "ic_01", ic_01);
    lv_xml_register_image(NULL, "ic_02", ic_02);
    lv_xml_register_image(NULL, "ic_03", ic_03);
    lv_xml_register_image(NULL, "ic_09", ic_09);
    lv_xml_register_image(NULL, "ic_10", ic_10);
    lv_xml_register_image(NULL, "ic_11", ic_11);
    lv_xml_register_image(NULL, "ic_13", ic_13);
    lv_xml_register_image(NULL, "ic_50", ic_50);
    lv_xml_register_image(NULL, "ic_pediatrics", ic_pediatrics);
    lv_xml_register_image(NULL, "yeye", yeye);
#endif

#if LV_USE_XML == 0
    /*--------------------
     *  Permanent screens
     *-------------------*/
    /* If XML is enabled it's assumed that the permanent screens are created
     * manaully from XML using lv_xml_create() */
#endif
}

/* Callbacks */

/**********************
 *   STATIC FUNCTIONS
 **********************/