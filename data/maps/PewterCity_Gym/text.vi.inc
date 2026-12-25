PewterCity_Gym_Text_BrockIntro::
    .string "Cậu đến rồi à. Tôi là PIERRE,\n"
    .string "THỦ LĨNH GYM ARGENTA.\p"
    .string "Ý chí cứng như đá của tôi\n"
    .string "thể hiện rõ cả ở POKéMON.\p"
    .string "POKéMON của tôi đều rắn như\n"
    .string "đá, và lì lợm, gan góc vô cùng.\p"
    .string "Đúng vậy - chúng đều\n"
    .string "thuộc hệ ĐÁ!\p"
    .string "Fuhaha! Biết là sẽ thua mà\n"
    .string "cậu vẫn dám thách đấu sao?\p"
    .string "Chắc danh dự HUẤN LUYỆN VIÊN\n"
    .string "đã thôi thúc cậu nhỉ.\p"
    .string "Được thôi!\n"
    .string "Hãy dốc hết sức cho tôi xem!{PLAY_BGM}{MUS_ENCOUNTER_GYM_LEADER}$"

@ NOTE: This defeat text actually causes a buffer overflow. It's too long for the gDisplayedStringBattle
@ buffer that it's put into, and it stomps all over the gBattleTextBuffs after, as well as the otherwise
@ unused array after that, sFlickerArray. Perhaps that's the reason why said array exists.
PewterCity_Gym_Text_BrockDefeat::
    .string "Tôi đã xem nhẹ cậu,\n"
    .string "nên mới thua.\p"
    .string "Để ghi nhận chiến thắng, tôi\n"
    .string "trao cho cậu HUY HIỆU ROCHE\l"
    .string "chính thức của LIGUE POKéMON.\p"
    .string "{FONT_NORMAL}{PLAYER} đã nhận HUY HIỆU ROCHE\n"
    .string "từ PIERRE!{PAUSE_MUSIC}{PLAY_BGM}{MUS_OBTAIN_BADGE}{PAUSE 0xFE}{PAUSE 0x56}{RESUME_MUSIC}\p"
    .string "{FONT_MALE}Có HUY HIỆU ROCHE, POKéMON\n"
    .string "của cậu sẽ mạnh hơn.\p"
    .string "Nó còn cho phép dùng chiêu\n"
    .string "LÓE SÁNG ngoài trận đấu.\p"
    .string "Dĩ nhiên POKéMON phải biết\n"
    .string "chiêu LÓE SÁNG mới dùng được.$"

PewterCity_Gym_Text_TakeThisWithYou::
    .string "Khoan đã!\n"
    .string "Cầm lấy cái này đi.$"

PewterCity_Gym_Text_ReceivedTM39FromBrock::
    .string "{PLAYER} đã nhận TM39\n"
    .string "từ PIERRE.$"

PewterCity_Gym_Text_ExplainTM39::
    .string "TM, tức Máy Kỹ Thuật, chứa\n"
    .string "một chiêu thức cho POKéMON.\p"
    .string "Dùng TM sẽ dạy chiêu đó\n"
    .string "cho một POKéMON.\p"
    .string "Mỗi TM chỉ dùng được 1 lần.\p"
    .string "Nên khi dùng, hãy chọn\n"
    .string "POKéMON thật cẩn thận.\p"
    .string "Mà thôi…\n"
    .string "TM39 chứa chiêu MỘ ĐÁ.\p"
    .string "Nó ném đá tảng vào đối thủ\n"
    .string "và làm giảm TỐC ĐỘ của nó.$"

PewterCity_Gym_Text_BrockPostBattle::
    .string "Thế giới rộng lớn này có\n"
    .string "đủ loại HUẤN LUYỆN VIÊN.\p"
    .string "Cậu có vẻ rất có năng khiếu\n"
    .string "làm HUẤN LUYỆN VIÊN POKéMON.\p"
    .string "Vậy để tôi gợi ý cho cậu.\p"
    .string "Hãy đến PHÒNG GYM AZURIA\n"
    .string "thử sức mình xem sao.$"

PewterCity_Gym_Text_DontHaveRoomForThis::
    .string "Cậu hết chỗ chứa cái này rồi.$"

PewterCity_Gym_Text_LiamIntro::
    .string "Đứng lại đó, nhóc!\p"
    .string "Cậu còn cách PIERRE cả vạn \n"
    .string "năm ánh sáng cơ!$"

PewterCity_Gym_Text_LiamDefeat::
    .string "Trời ạ!\p"
    .string "Năm ánh sáng đâu đo thời gian…\n"
    .string "Nó đo khoảng cách mà!$"

PewterCity_Gym_Text_LiamPostBattle::
    .string "Cậu cũng cừ đấy.\n"
    .string "…Nhưng chưa bằng PIERRE!$"

PewterCity_Gym_Text_LetMeTakeYouToTheTop::
    .string "Chào!\n"
    .string "Cậu có muốn mơ lớn không?\p"
    .string "Cậu có dám mơ trở thành\n"
    .string "NHÀ VÔ ĐỊCH POKéMON không?\p"
    .string "Tôi không phải HUẤN LUYỆN VIÊN,\n"
    .string "nhưng tôi biết bí quyết thắng.\p"
    .string "Để tôi đưa cậu tới đỉnh vinh quang!$"

PewterCity_Gym_Text_LetsGetHappening::
    .string "Được rồi!\n"
    .string "Bắt đầu thôi nào!$"

PewterCity_Gym_Text_TryDifferentPartyOrders::
    .string "POKéMON ra trận đầu tiên nằm\n"
    .string "bên trái DANH SÁCH POKéMON.\p"
    .string "Đổi thứ tự POKéMON có thể\n"
    .string "giúp cậu giành lợi thế.\p"
    .string "Thử nhiều thứ tự khác nhau\n"
    .string "cho hợp với đội đối thủ.$"

PewterCity_Gym_Text_ItsFreeLetsGetHappening::
    .string "Đây là dịch vụ miễn phí!\n"
    .string "Bắt đầu thôi nào!$"

PewterCity_Gym_Text_YoureChampMaterial::
    .string "Đúng như tôi nghĩ!\n"
    .string "Cậu có tố chất NHÀ VÔ ĐỊCH!$"

PewterCity_Gym_Text_GymStatue::
    .string "PHÒNG GYM ARGENTA\n"
    .string "THỦ LĨNH: PIERRE\p"
    .string "NGƯỜI THẮNG CUỘC:\n"
    .string "{RIVAL}$"

PewterCity_Gym_Text_GymStatuePlayerWon::
    .string "PHÒNG GYM ARGENTA\n"
    .string "THỦ LĨNH: PIERRE\p"
    .string "NGƯỜI THẮNG CUỘC:\n"
    .string "{RIVAL}, {PLAYER}$"

