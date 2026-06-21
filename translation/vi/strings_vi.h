// Vietnamese UI/menu translation — BATCH 1 (draft, not yet wired into the build).
// Purpose: measure how many distinct Vietnamese glyph slots real menu text needs.
// Scan with: tools/loc/scan_charset.py translation/vi/strings_vi.h
//
// Control tokens ({STR_VAR_1}, {PAUSE_UNTIL_PRESS}, ¥, é in "POKéMON", etc.) are
// kept verbatim. Proper nouns POKéMON / TM / HM / PP / HP are conventionally kept.

// --- Title / main menu ---
const u8 gText_NewGame[] = _("TRÒ CHƠI MỚI");
const u8 gText_Continue[] = _("TIẾP TỤC");
const u8 gText_MainMenuTime[] = _("THỜI GIAN");
const u8 gText_MysteryGift[] = _("QUÀ BÍ ẨN");

// --- Start / field menu ---
const u8 gText_MenuPokedex[] = _("POKéDEX");
const u8 gText_MenuPokemon[] = _("POKéMON");
const u8 gText_MenuBag[] = _("TÚI");
const u8 gText_MenuSave[] = _("LƯU");
const u8 gText_MenuOption[] = _("TÙY CHỌN");
const u8 gText_MenuExit[] = _("THOÁT");
const u8 gText_MenuRetire[] = _("BỎ CUỘC");

// --- Yes / No / confirm ---
const u8 gText_Yes[] = _("CÓ");
const u8 gText_No[] = _("KHÔNG");
const u8 gText_YesNo[] = _("CÓ\nKHÔNG");
const u8 gText_OK[] = _("ĐƯỢC");
const u8 gMenuText_Confirm[] = _("XÁC NHẬN");
const u8 gText_Cancel7[] = _("HỦY");

// --- Common item / party actions ---
const u8 gOtherText_Use[] = _("DÙNG");
const u8 gOtherText_Toss[] = _("VỨT");
const u8 gOtherText_Give[] = _("ĐƯA");
const u8 gOtherText_Register[] = _("ĐĂNG KÝ");
const u8 gOtherText_Check[] = _("KIỂM TRA");
const u8 gOtherText_Walk[] = _("ĐI BỘ");
const u8 gOtherText_Open[] = _("MỞ");
const u8 gOtherText_Exit[] = _("THOÁT");
const u8 gText_Item[] = _("VẬT PHẨM");
const u8 gText_Take[] = _("LẤY");
const u8 gText_Store[] = _("CẤT");
const u8 gText_Summary5[] = _("TÓM TẮT");
const u8 gText_Switch2[] = _("ĐỔI");
const u8 gText_SendOut[] = _("RA TRẬN");

// --- Bag pockets ---
const u8 gText_Items2[] = _("VẬT PHẨM");
const u8 gText_KeyItems2[] = _("VẬT PHẨM QUAN TRỌNG");
const u8 gText_CloseBag[] = _("ĐÓNG TÚI");

// --- Shop ---
const u8 gText_ShopBuy[] = _("MUA");
const u8 gText_ShopSell[] = _("BÁN");
const u8 gText_ShopQuit[] = _("HẸN GẶP LẠI!");
const u8 gText_QuitShopping[] = _("Ngừng mua sắm.");
const u8 gText_HereYouGoThankYou[] = _("Của bạn đây!\nCảm ơn nhé!");
const u8 gText_YouDontHaveMoney[] = _("Bạn không đủ tiền.{PAUSE_UNTIL_PRESS}");

// --- Save ---
const u8 gText_MenuPlayer[] = _("{PLAYER}");
const u8 gSaveStatName_Player[] = _("NGƯỜI CHƠI");
const u8 gSaveStatName_Badges[] = _("HUY HIỆU");
const u8 gSaveStatName_Time[] = _("THỜI GIAN");

// --- Common party / battle messages ---
const u8 gText_ChoosePokemon[] = _("Chọn một POKéMON.");
const u8 gText_MoveToWhere[] = _("Chuyển đến đâu?");
const u8 gText_TeachWhichPokemon[] = _("Dạy POKéMON nào?");
const u8 gText_UseOnWhichPokemon[] = _("Dùng cho POKéMON nào?");
const u8 gText_GiveToWhichPokemon[] = _("Đưa cho POKéMON nào?");
const u8 gText_WhatWouldYouLikeToDo[] = _("Bạn muốn làm gì?");
const u8 gText_ThereIsNoPokemon[] = _("Không có\nPOKéMON nào.");
const u8 gText_PkmnLearnedMove3[] = _("{STR_VAR_1} đã học\n{STR_VAR_2}!");
const u8 gText_WhichMoveToForget[] = _("Quên chiêu thức nào?{PAUSE_UNTIL_PRESS}");
const u8 gText_PkmnElevatedToLvVar2[] = _("{STR_VAR_1} đã lên\ncấp {STR_VAR_2}.");
const u8 gText_PkmnWokeUp2[] = _("{STR_VAR_1} đã tỉnh dậy.{PAUSE_UNTIL_PRESS}");
const u8 gText_PPWasRestored[] = _("PP đã được hồi phục.{PAUSE_UNTIL_PRESS}");
const u8 gText_NotEnoughHp[] = _("Không đủ HP‥");

// --- HM/field move descriptions ---
const u8 gText_CutATreeOrGrass[] = _("Chặt cây hoặc cỏ.");
const u8 gText_FlyToAKnownTown[] = _("Bay tới thị trấn đã biết.");
const u8 gText_TravelOnWater[] = _("Di chuyển trên mặt nước.");
const u8 gText_MoveHeavyBoulders[] = _("Đẩy tảng đá nặng.");
const u8 gText_LightUpDarkness[] = _("Thắp sáng bóng tối.");
const u8 gText_EscapeFromHere[] = _("Thoát khỏi nơi đây.");
const u8 gText_EnjoyCycling[] = _("Đạp xe vui vẻ nhé!");

// --- Status conditions / misc ---
const u8 gText_HallOfFame[] = _("ĐẠI SẢNH DANH VỌNG");
const u8 gText_Quit[] = _("THOÁT");
const u8 gText_Name[] = _("TÊN");
const u8 gText_Boy[] = _("NAM");
const u8 gText_Girl[] = _("NỮ");
