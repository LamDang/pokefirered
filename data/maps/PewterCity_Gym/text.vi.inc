PewterCity_Gym_Text_BrockIntro::
    .string "Vậy, cậu tới rồi. Tôi là PIERRE.\n"
    .string "Tôi là CHỦ PHÒNG GYM ARGENTA.\p"
    .string "Ý chí cứng như đá của tôi thể hiện\n"
    .string "rõ ngay cả ở POKéMON của tôi.\p"
    .string "POKéMON của tôi đều cứng như đá,\n"
    .string "và rất kiên cường, gan dạ.\p"
    .string "Đúng vậy - POKéMON của tôi đều\n"
    .string "thuộc hệ ĐÁ!\p"
    .string "Fuhaha! Cậu định thách đấu tôi dù\n"
    .string "biết mình sẽ thua sao?\p"
    .string "Đó là danh dự HUẤN LUYỆN VIÊN thôi\n"
    .string "thúc cậu thách đấu tôi.\p"
    .string "Được thôi!\n"
    .string "Cho tôi xem hết sức cậu!{PLAY_BGM}{MUS_ENCOUNTER_GYM_LEADER}$"

@ NOTE: This defeat text actually causes a buffer overflow. It's too long for the gDisplayedStringBattle
@ buffer that it's put into, and it stomps all over the gBattleTextBuffs after, as well as the otherwise
@ unused array after that, sFlickerArray. Perhaps that's the reason why said array exists.
PewterCity_Gym_Text_BrockDefeat::
    .string "Tôi đã coi thường cậu, nên\n"
    .string "tôi đã thua.\p"
    .string "Để chứng minh chiến thắng, tôi trao\n"
    .string "cho cậu thứ này…HUY HIỆU ĐÁ\l"
    .string "chính thức của LIÊN ĐOÀN POKéMON.\p"
    .string "{FONT_NORMAL}{PLAYER} đã nhận HUY HIỆU ĐÁ\n"
    .string "từ PIERRE!{PAUSE_MUSIC}{PLAY_BGM}{MUS_OBTAIN_BADGE}{PAUSE 0xFE}{PAUSE 0x56}{RESUME_MUSIC}\p"
    .string "{FONT_MALE}Chỉ cần có HUY HIỆU ĐÁ là POKéMON\n"
    .string "của cậu sẽ mạnh hơn.\p"
    .string "Nó còn cho phép dùng chiêu FLASH\n"
    .string "ở ngoài trận đấu.\p"
    .string "Tất nhiên, POKéMON phải biết chiêu\n"
    .string "FLASH thì mới dùng được.$"

PewterCity_Gym_Text_TakeThisWithYou::
    .string "Khoan đã!\n"
    .string "Mang theo thứ này.$"

PewterCity_Gym_Text_ReceivedTM39FromBrock::
    .string "{PLAYER} đã nhận TM39\n"
    .string "từ PIERRE.$"

PewterCity_Gym_Text_ExplainTM39::
    .string "TM, Máy Kỹ Thuật, chứa một\n"
    .string "chiêu thức cho POKéMON.\p"
    .string "Dùng TM sẽ dạy chiêu thức trong đó\n"
    .string "cho một POKéMON.\p"
    .string "Mỗi TM chỉ dùng được một lần.\p"
    .string "Nên khi dùng, hãy chọn POKéMON\n"
    .string "thật cẩn thận.\p"
    .string "Dù sao thì…\n"
    .string "TM39 chứa chiêu ROCK TOMB.\p"
    .string "Nó ném đá vào đối thủ và làm\n"
    .string "giảm TỐC ĐỘ của chúng.$"

PewterCity_Gym_Text_BrockPostBattle::
    .string "Có đủ loại HUẤN LUYỆN VIÊN trong\n"
    .string "thế giới rộng lớn này.\p"
    .string "Cậu có vẻ rất có tài làm HUẤN\n"
    .string "LUYỆN VIÊN POKéMON.\p"
    .string "Vậy để tôi gợi ý cho cậu.\p"
    .string "Hãy đến GYM ở AZURIA và thử thách\n"
    .string "khả năng của mình.$"

PewterCity_Gym_Text_DontHaveRoomForThis::
    .string "Cậu không còn chỗ cho thứ này.$"

PewterCity_Gym_Text_LiamIntro::
    .string "Đứng lại đó, nhóc!\p"
    .string "Cậu còn cách PIERRE cả vạn \n"
    .string "năm ánh sáng cơ!$"

PewterCity_Gym_Text_LiamDefeat::
    .string "Trời ạ!\p"
    .string "Năm ánh sáng đâu phải thời gian…\n"
    .string "Nó đo khoảng cách mà!$"

PewterCity_Gym_Text_LiamPostBattle::
    .string "Cậu cũng cừ đấy.\n"
    .string "…Nhưng chưa bằng PIERRE đâu!$"

PewterCity_Gym_Text_LetMeTakeYouToTheTop::
    .string "Chào!\n"
    .string "Cậu muốn mơ lớn không?\p"
    .string "Cậu dám mơ trở thành nhà vô địch\n"
    .string "POKéMON không?\p"
    .string "Tôi không phải HUẤN LUYỆN VIÊN,\n"
    .string "nhưng có thể mách cậu cách thắng.\p"
    .string "Để tôi đưa cậu lên đỉnh cao!$"

PewterCity_Gym_Text_LetsGetHappening::
    .string "Được rồi!\n"
    .string "Bắt đầu thôi nào!$"

PewterCity_Gym_Text_TryDifferentPartyOrders::
    .string "POKéMON ra trận đầu tiên nằm bên\n"
    .string "trái DANH SÁCH POKéMON.\p"
    .string "Bằng cách đổi thứ tự POKéMON,\n"
    .string "cậu có thể giành lợi thế.\p"
    .string "Thử các thứ tự khác nhau cho hợp\n"
    .string "với đội của đối thủ.$"

PewterCity_Gym_Text_ItsFreeLetsGetHappening::
    .string "Đây là dịch vụ miễn phí!\n"
    .string "Bắt đầu thôi nào!$"

PewterCity_Gym_Text_YoureChampMaterial::
    .string "Đúng như tôi nghĩ!\n"
    .string "Cậu là chất nhà vô địch POKéMON!$"

PewterCity_Gym_Text_GymStatue::
    .string "GYM POKéMON ARGENTA\n"
    .string "CHỦ PHÒNG: PIERRE\p"
    .string "HUẤN LUYỆN VIÊN THẮNG:\n"
    .string "{RIVAL}$"

PewterCity_Gym_Text_GymStatuePlayerWon::
    .string "GYM POKéMON ARGENTA\n"
    .string "CHỦ PHÒNG: PIERRE\p"
    .string "HUẤN LUYỆN VIÊN THẮNG:\n"
    .string "{RIVAL}, {PLAYER}$"

