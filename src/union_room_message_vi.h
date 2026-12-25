
ALIGNED(4) const u8 gText_UR_EmptyString[] = _("");
ALIGNED(4) const u8 gText_UR_Colon[] = _(":");
ALIGNED(4) const u8 gText_UR_ID[] = _("{ID}");
ALIGNED(4) const u8 gText_UR_PleaseStartOver[] = _("Vui lòng bắt đầu lại từ đầu.");
ALIGNED(4) const u8 gText_UR_WirelessSearchCanceled[] = _("Đã hủy tìm kiếm HỆ THỐNG\nLIÊN LẠC KHÔNG DÂY.");
ALIGNED(4) static const u8 sText_AwaitingCommunucation2[] = _("ともだちからの れんらくを\nまっています");
ALIGNED(4) const u8 gText_UR_AwaitingCommunication[] = _("{STR_VAR_1}! Đang chờ\nliên lạc từ người chơi khác.");
ALIGNED(4) const u8 gText_UR_AwaitingLinkPressStart[] = _("{STR_VAR_1}! Đang chờ kết nối!\nNhấn START khi mọi người sẵn sàng.");

ALIGNED(4) static const u8 sText_SingleBattle[] = _("シングルバトルを かいさいする");
ALIGNED(4) static const u8 sText_DoubleBattle[] = _("ダブルバトルを かいさいする");
ALIGNED(4) static const u8 sText_MultiBattle[] = _("マルチバトルを かいさいする");
ALIGNED(4) static const u8 sText_TradePokemon[] = _("ポケモンこうかんを かいさいする");
ALIGNED(4) static const u8 sText_Chat[] = _("チャットを かいさいする");
ALIGNED(4) static const u8 sText_DistWonderCard[] = _("ふしぎなカードをくばる");
ALIGNED(4) static const u8 sText_DistWonderNews[] = _("ふしぎなニュースをくばる");
ALIGNED(4) static const u8 sText_DistMysteryEvent[] = _("ふしぎなできごとを かいさいする");
ALIGNED(4) static const u8 sText_HoldPokemonJump[] = _("なわとびを かいさいする");
ALIGNED(4) static const u8 sText_HoldBerryCrush[] = _("きのみマッシャーを かいさいする");
ALIGNED(4) static const u8 sText_HoldBerryPicking[] = _("きのみどりを かいさいする");
ALIGNED(4) static const u8 sText_HoldSpinTrade[] = _("ぐるぐるこうかんを かいさいする");
ALIGNED(4) static const u8 sText_HoldSpinShop[] = _("ぐるぐるショップを かいさいする");

// Unused
static const u8 *const sLinkGroupActionTexts[] = {
    sText_SingleBattle,
    sText_DoubleBattle,
    sText_MultiBattle,
    sText_TradePokemon,
    sText_Chat,
    sText_DistWonderCard,
    sText_DistWonderNews,
    sText_DistWonderCard,
    sText_HoldPokemonJump,
    sText_HoldBerryCrush,
    sText_HoldBerryPicking,
    sText_HoldBerryPicking,
    sText_HoldSpinTrade,
    sText_HoldSpinShop
};

static const u8 sText_1PlayerNeeded[] = _("Cần thêm\n1 người.");
static const u8 sText_2PlayersNeeded[] = _("Cần thêm\n2 người.");
static const u8 sText_3PlayersNeeded[] = _("Cần thêm\n3 người.");
static const u8 sText_4PlayersNeeded[] = _("あと4にん\nひつよう");
static const u8 sText_2PlayerMode[] = _("CHẾ ĐỘ\n2 NGƯỜI");
static const u8 sText_3PlayerMode[] = _("CHẾ ĐỘ\n3 NGƯỜI");
static const u8 sText_4PlayerMode[] = _("CHẾ ĐỘ\n4 NGƯỜI");
static const u8 sText_5PlayerMode[] = _("CHẾ ĐỘ\n5 NGƯỜI");

const u8 *const gTexts_UR_PlayersNeededOrMode[][5] = {
    { // 2 players required
        sText_1PlayerNeeded,
        sText_2PlayerMode
    },
    { // 4 players required
        sText_3PlayersNeeded,
        sText_2PlayersNeeded,
        sText_1PlayerNeeded,
        sText_4PlayerMode
    },
    { // 2-5 players required
        sText_1PlayerNeeded,
        sText_2PlayerMode,
        sText_3PlayerMode,
        sText_4PlayerMode,
        sText_5PlayerMode
    },
    { // 3-5 players required
        sText_2PlayersNeeded,
        sText_1PlayerNeeded,
        sText_3PlayerMode,
        sText_4PlayerMode,
        sText_5PlayerMode
    }
};

ALIGNED(4) const u8 gText_UR_BButtonCancel[] = _("{B_BUTTON}HỦY");
ALIGNED(4) static const u8 sText_SearchingForParticipants[] = _("ため\nさんかしゃ ぼしゅうちゅう です！");
ALIGNED(4) const u8 gText_UR_PlayerContactedYouForXAccept[] = _("{STR_VAR_2} mời bạn tham gia\n{STR_VAR_1}. Đồng ý không?");
ALIGNED(4) const u8 gText_UR_PlayerContactedYouShareX[] = _("{STR_VAR_2} đã liên hệ với bạn.\nChia sẻ {STR_VAR_1} không?");
ALIGNED(4) const u8 gText_UR_PlayerContactedYouAddToMembers[] = _("{STR_VAR_2} đã liên hệ với bạn.\nThêm vào nhóm không?");
ALIGNED(4) const u8 gText_UR_AreTheseMembersOK[] = _("{STR_VAR_1}!\nĐồng ý với các thành viên này chứ?");
ALIGNED(4) const u8 gText_UR_CancelModeWithTheseMembers[] = _("Hủy chế độ {STR_VAR_1}\nvới các thành viên này?");
ALIGNED(4) const u8 gText_UR_AnOKWasSentToPlayer[] = _("Đã gửi “OK”\ncho {STR_VAR_1}.");

ALIGNED(4) static const u8 sText_OtherTrainerUnavailableNow[] = _("HUẤN LUYỆN VIÊN kia hiện có vẻ\nkhông rảnh…\p");
ALIGNED(4) static const u8 sText_CantTransmitTrainerTooFar[] = _("Không thể liên lạc với\nHUẤN LUYỆN VIÊN ở quá xa.\p");
ALIGNED(4) static const u8 sText_TrainersNotReadyYet[] = _("HUẤN LUYỆN VIÊN kia chưa\nsẵn sàng.\p");

const u8 *const gTexts_UR_CantTransmitToTrainer[] = {
    sText_CantTransmitTrainerTooFar,
    sText_TrainersNotReadyYet
};

ALIGNED(4) const u8 gText_UR_ModeWithTheseMembersWillBeCanceled[] = _("Chế độ {STR_VAR_1} với các\nthành viên này sẽ bị hủy.{PAUSE 90}");
ALIGNED(4) static const u8 sText_MemberNoLongerAvailable[] = _("Có một thành viên không thể\ntiếp tục tham gia.\p");

const u8 *const gTexts_UR_PlayerUnavailable[] = {
    sText_OtherTrainerUnavailableNow,
    sText_MemberNoLongerAvailable
};

ALIGNED(4) static const u8 sText_TrainerAppearsUnavailable[] = _("HUẤN LUYỆN VIÊN kia có vẻ\nkhông rảnh…\p");
ALIGNED(4) const u8 gText_UR_PlayerSentBackOK[] = _("{STR_VAR_1} đã trả lời “OK”!");
ALIGNED(4) const u8 gText_UR_PlayerOKdRegistration[] = _("{STR_VAR_1} đã đồng ý cho bạn\nvào nhóm.");
ALIGNED(4) static const u8 sText_PlayerRepliedNo[] = _("{STR_VAR_1} trả lời: “Không…”\p");
ALIGNED(4) const u8 gText_UR_AwaitingOtherMembers[] = _("{STR_VAR_1}!\nĐang chờ các thành viên khác!");
ALIGNED(4) const u8 gText_UR_QuitBeingMember[] = _("Rời khỏi nhóm?");
ALIGNED(4) static const u8 sText_StoppedBeingMember[] = _("Bạn đã rời khỏi nhóm.\p");

const u8 *const gTexts_UR_PlayerDisconnected[] = {
    [RFU_STATUS_OK]                  = NULL,
    [RFU_STATUS_FATAL_ERROR]         = sText_MemberNoLongerAvailable,
    [RFU_STATUS_CONNECTION_ERROR]    = sText_TrainerAppearsUnavailable,
    [RFU_STATUS_CHILD_SEND_COMPLETE] = NULL,
    [RFU_STATUS_NEW_CHILD_DETECTED]  = NULL,
    [RFU_STATUS_JOIN_GROUP_OK]       = NULL,
    [RFU_STATUS_JOIN_GROUP_NO]       = sText_PlayerRepliedNo,
    [RFU_STATUS_WAIT_ACK_JOIN_GROUP] = NULL,
    [RFU_STATUS_LEAVE_GROUP_NOTICE]  = NULL,
    [RFU_STATUS_LEAVE_GROUP]         = sText_StoppedBeingMember
};

ALIGNED(4) const u8 gText_UR_WirelessLinkEstablished[] = _("Đã thiết lập kết nối HỆ THỐNG\nLIÊN LẠC KHÔNG DÂY.");
ALIGNED(4) const u8 gText_UR_WirelessLinkDropped[] = _("Kết nối HỆ THỐNG LIÊN LẠC\nKHÔNG DÂY đã bị mất…");
ALIGNED(4) const u8 gText_UR_LinkWithFriendDropped[] = _("Đã mất kết nối với\nngười bạn kia…");
ALIGNED(4) static const u8 sText_PlayerRepliedNo2[] = _("{STR_VAR_1} trả lời: “Không…”");

const u8 *const gTexts_UR_LinkDropped[] = {
    [RFU_STATUS_OK]                  = NULL,
    [RFU_STATUS_FATAL_ERROR]         = gText_UR_LinkWithFriendDropped,
    [RFU_STATUS_CONNECTION_ERROR]    = gText_UR_LinkWithFriendDropped,
    [RFU_STATUS_CHILD_SEND_COMPLETE] = NULL,
    [RFU_STATUS_NEW_CHILD_DETECTED]  = NULL,
    [RFU_STATUS_JOIN_GROUP_OK]       = NULL,
    [RFU_STATUS_JOIN_GROUP_NO]       = sText_PlayerRepliedNo2,
    [RFU_STATUS_WAIT_ACK_JOIN_GROUP] = NULL,
    [RFU_STATUS_LEAVE_GROUP_NOTICE]  = NULL,
    [RFU_STATUS_LEAVE_GROUP]         = NULL
};

ALIGNED(4) static const u8 sText_DoYouWantXMode[] = _("Bạn muốn chọn chế độ\n{STR_VAR_2} à?");
ALIGNED(4) static const u8 sText_DoYouWantXMode2[] = _("Bạn muốn chọn chế độ\n{STR_VAR_2} à?");

// Unused
static const u8 *const sDoYouWantModeTexts[] = {
    sText_DoYouWantXMode,
    sText_DoYouWantXMode2
};

ALIGNED(4) static const u8 sText_CommunicatingPleaseWait[] = _("はなしかけています…\nしょうしょう おまちください"); // Unused
ALIGNED(4) const u8 gText_UR_AwaitingPlayersResponseAboutTrade[] = _("Đang chờ {STR_VAR_1} trả lời\nvề việc trao đổi…");

ALIGNED(4) static const u8 sText_Communicating[] = _("Đang liên lạc{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.\n{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.");
ALIGNED(4) static const u8 sText_CommunicatingWithPlayer[] = _("Đang liên lạc với {STR_VAR_1}{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.\n{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.");
ALIGNED(4) static const u8 sText_PleaseWaitAWhile[] = _("Vui lòng đợi một lúc{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.\n{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.");

const u8 *const gTexts_UR_CommunicatingWait[] = {
    sText_Communicating,
    sText_CommunicatingWithPlayer,
    sText_PleaseWaitAWhile
};

ALIGNED(4) static const u8 sText_HiDoSomethingMale[] = _("Chào!\nBạn có muốn làm gì không?");
ALIGNED(4) static const u8 sText_HiDoSomethingFemale[] = _("Xin chào!\nBạn có muốn làm gì cùng mình không?");
ALIGNED(4) static const u8 sText_HiDoSomethingAgainMale[] = _("{STR_VAR_1}: Chào, lại gặp nhau rồi!\nLần này bạn muốn làm gì?");
ALIGNED(4) static const u8 sText_HiDoSomethingAgainFemale[] = _("{STR_VAR_1}: Ồ! {PLAYER}, chào bạn!\nBạn có muốn làm gì không?");

const u8 *const gTexts_UR_HiDoSomething[][GENDER_COUNT] = {
    {
        sText_HiDoSomethingMale,
        sText_HiDoSomethingFemale
    }, {
        sText_HiDoSomethingAgainMale,
        sText_HiDoSomethingAgainFemale
    }
};

ALIGNED(4) static const u8 sText_DoSomethingMale[] = _("Muốn làm gì không?");
ALIGNED(4) static const u8 sText_DoSomethingFemale[] = _("Bạn có muốn làm điều gì không?");
ALIGNED(4) static const u8 sText_DoSomethingAgainMale[] = _("{STR_VAR_1}: Giờ bạn muốn làm\ngì nào?");
ALIGNED(4) static const u8 sText_DoSomethingAgainFemale[] = _("{STR_VAR_1}’また なにかする？");

// Unused
static const u8 *const sDoSomethingTexts[][GENDER_COUNT] = {
    {
        sText_DoSomethingMale,
        sText_DoSomethingFemale
    }, {
        sText_DoSomethingAgainMale,
        sText_DoSomethingAgainMale // was probably supposed to be sText_DoSomethingAgainFemale
    }
};

ALIGNED(4) static const u8 sText_SomebodyHasContactedYou[] = _("Ai đó đã liên hệ với bạn.{PAUSE 60}");
ALIGNED(4) static const u8 sText_PlayerHasContactedYou[] = _("{STR_VAR_1} đã liên hệ với bạn.{PAUSE 60}");

const u8 *const gTexts_UR_PlayerContactedYou[] = {
    sText_SomebodyHasContactedYou,
    sText_PlayerHasContactedYou
};

ALIGNED(4) static const u8 sText_AwaitingResponseFromTrainer[] = _("Đang chờ phản hồi từ\nHUẤN LUYỆN VIÊN kia…");
ALIGNED(4) static const u8 sText_AwaitingResponseFromPlayer[] = _("Đang chờ phản hồi từ\n{STR_VAR_1}…");

const u8 *const gTexts_UR_AwaitingResponse[] = {
    sText_AwaitingResponseFromTrainer,
    sText_AwaitingResponseFromPlayer
};

ALIGNED(4) static const u8 sText_AwaitingResponseCancelBButton[] = _("あいての ていあんを まっています\nビーボタンで キャンセル");

ALIGNED(4) const u8 gText_UR_ShowTrainerCard[] = _("HUẤN LUYỆN VIÊN kia đã cho bạn\nxem THẺ HUẤN LUYỆN VIÊN của họ.\pBạn có muốn cho xem\nTHẺ HUẤN LUYỆN VIÊN của mình không?");
ALIGNED(4) const u8 gText_UR_BattleChallenge[] = _("HUẤN LUYỆN VIÊN kia thách\nbạn đấu.\pBạn có nhận lời\nthách đấu không?");
ALIGNED(4) const u8 gText_UR_ChatInvitation[] = _("HUẤN LUYỆN VIÊN kia mời bạn\ntrò chuyện.\pBạn có nhận lời mời\ntrò chuyện không?");
ALIGNED(4) const u8 gText_UR_OfferToTradeMon[] = _("Có người đề nghị trao đổi\nPOKéMON bạn đã đăng ký:\p{DYNAMIC 1} Lv. {DYNAMIC 0}\nđổi lấy {DYNAMIC 3} Lv. {DYNAMIC 2}.\pBạn có nhận lời đề nghị\ntrao đổi này không?");
ALIGNED(4) const u8 gText_UR_OfferToTradeEgg[] = _("Có lời đề nghị đổi TRỨNG\nbạn đã đăng ký.\lBạn có nhận lời đề nghị này không?");
ALIGNED(4) const u8 gText_UR_ChatDropped[] = _("Cuộc trò chuyện đã bị ngắt.\p");
ALIGNED(4) const u8 gText_UR_OfferDeclined1[] = _("Bạn đã từ chối lời đề nghị.\p");
ALIGNED(4) const u8 gText_UR_OfferDeclined2[] = _("Bạn đã từ chối lời đề nghị.\p");
ALIGNED(4) const u8 gText_UR_ChatEnded[] = _("Cuộc trò chuyện đã kết thúc.\p");

// Unused
static const u8 *const sInvitationTexts[] = {
    gText_UR_ShowTrainerCard,
    gText_UR_BattleChallenge,
    gText_UR_ChatInvitation,
    gText_UR_OfferToTradeMon
};

ALIGNED(4) static const u8 sText_JoinChatMale[] = _("Ồ, này! Bọn mình đang tán gẫu.\nBạn vào cùng không?");
ALIGNED(4) static const u8 sText_PlayerJoinChatMale[] = _("{STR_VAR_1}: Này, {PLAYER}!\nBọn mình đang tán gẫu.\lBạn vào cùng không?");
ALIGNED(4) static const u8 sText_JoinChatFemale[] = _("Ồ, chào! Bọn mình đang trò chuyện.\nBạn có muốn tham gia không?");
ALIGNED(4) static const u8 sText_PlayerJoinChatFemale[] = _("{STR_VAR_1}: Ồ, chào {PLAYER}!\nBọn mình đang trò chuyện.\lBạn có muốn tham gia không?");

const u8 *const gTexts_UR_JoinChat[][GENDER_COUNT] = {
    {
        sText_JoinChatMale,
        sText_JoinChatFemale
    }, {
        sText_PlayerJoinChatMale,
        sText_PlayerJoinChatFemale
    }
};

ALIGNED(4) const u8 gText_UR_TrainerAppearsBusy[] = _("……\nHUẤN LUYỆN VIÊN này có vẻ đang bận…\p");
ALIGNED(4) static const u8 sText_WaitForBattleMale[] = _("Đấu à?\nĐược thôi, đợi mình một chút nhé.");
ALIGNED(4) static const u8 sText_WaitForChatMale[] = _("Muốn tán gẫu à?\nĐược, đợi chút nhé.");
ALIGNED(4) static const u8 sText_ShowTrainerCardMale[] = _("Được thôi! Coi như “lời chào”,\nđây là THẺ HUẤN LUYỆN VIÊN của mình.");
ALIGNED(4) static const u8 sText_WaitForBattleFemale[] = _("Đấu à? Được chứ, nhưng cho mình\nchút thời gian chuẩn bị nhé.");
ALIGNED(4) static const u8 sText_WaitForChatFemale[] = _("Bạn muốn trò chuyện à?\nĐược, nhưng đợi mình một lát nhé.");
ALIGNED(4) static const u8 sText_ShowTrainerCardFemale[] = _("Để làm quen, mình cho bạn xem\nTHẺ HUẤN LUYỆN VIÊN của mình nhé.");

const u8 *const gTexts_UR_WaitOrShowCard[GENDER_COUNT][4] = {
    {
        sText_WaitForBattleMale,
        sText_WaitForChatMale,
        NULL,
        sText_ShowTrainerCardMale
    }, {
        sText_WaitForBattleFemale,
        sText_WaitForChatFemale,
        NULL,
        sText_ShowTrainerCardFemale
    }
};

ALIGNED(4) static const u8 sText_WaitForChatMale2[] = _("チャットだね！\nわかった ちょっと まってて！");
ALIGNED(4) static const u8 sText_DoneWaitingBattleMale[] = _("Cảm ơn đã chờ!\nBắt đầu trận đấu thôi!{PAUSE 60}");
ALIGNED(4) static const u8 sText_DoneWaitingChatMale[] = _("Được rồi!\nTán gẫu thôi!{PAUSE 60}");
ALIGNED(4) static const u8 sText_DoneWaitingBattleFemale[] = _("Xin lỗi đã để bạn chờ!\nBắt đầu thôi!{PAUSE 60}");
ALIGNED(4) static const u8 sText_DoneWaitingChatFemale[] = _("Xin lỗi đã để bạn chờ!\nTrò chuyện nào.{PAUSE 60}");
ALIGNED(4) static const u8 sText_TradeWillBeStarted[] = _("Cuộc trao đổi sắp bắt đầu.{PAUSE 60}");
ALIGNED(4) static const u8 sText_BattleWillBeStarted[] = _("Trận đấu sắp bắt đầu.{PAUSE 60}");
ALIGNED(4) static const u8 sText_EnteringChat[] = _("Đang vào cuộc trò chuyện…{PAUSE 60}");

const u8 *const gTexts_UR_StartActivity[][GENDER_COUNT][3] = {
    {
        {
            sText_BattleWillBeStarted,
            sText_EnteringChat,
            sText_TradeWillBeStarted
        }, {
            sText_BattleWillBeStarted,
            sText_EnteringChat,
            sText_TradeWillBeStarted
        }
    }, {
        {
            sText_DoneWaitingBattleMale,
            sText_DoneWaitingChatMale,
            sText_TradeWillBeStarted
        }, {
            sText_DoneWaitingBattleFemale,
            sText_DoneWaitingChatFemale,
            sText_TradeWillBeStarted
        }
    }
};

ALIGNED(4) static const u8 sText_BattleDeclinedMale[] = _("Xin lỗi! Hình như POKéMON\ncủa mình đang không khỏe lắm.\lĐể lần khác mình đấu với bạn nhé.\p");
ALIGNED(4) static const u8 sText_BattleDeclinedFemale[] = _("Thật xin lỗi, nhưng POKéMON của\nmình đang không được khỏe…\pĐể lần khác chúng ta đấu nhé.\p");

const u8 *const gTexts_UR_BattleDeclined[GENDER_COUNT] = {
    sText_BattleDeclinedMale,
    sText_BattleDeclinedFemale
};

ALIGNED(4) static const u8 sText_ShowTrainerCardDeclinedMale[] = _("Hả? THẺ HUẤN LUYỆN VIÊN của mình…\nĐâu mất rồi nhỉ?\lXin lỗi! Để lần khác nhé!\p");
ALIGNED(4) static const u8 sText_ShowTrainerCardDeclinedFemale[] = _("Ơ? Mình để THẺ HUẤN LUYỆN VIÊN\nở đâu rồi nhỉ?…\lXin lỗi! Để sau mình cho xem nhé!\p");

const u8 *const gTexts_UR_ShowTrainerCardDeclined[GENDER_COUNT] = {
    sText_ShowTrainerCardDeclinedMale,
    sText_ShowTrainerCardDeclinedFemale
};

ALIGNED(4) static const u8 sText_IfYouWantToDoSomethingMale[] = _("Nếu muốn làm gì cùng mình,\ncứ gọi một tiếng nhé!\p");
ALIGNED(4) static const u8 sText_IfYouWantToDoSomethingFemale[] = _("Nếu muốn làm gì cùng mình,\nđừng ngại nhé.\p");

const u8 *const gTexts_UR_IfYouWantToDoSomething[GENDER_COUNT] = {
    sText_IfYouWantToDoSomethingMale,
    sText_IfYouWantToDoSomethingFemale
};

ALIGNED(4) const u8 gText_UR_TrainerBattleBusy[] = _("Ối! Xin lỗi, mình đang bận\nviệc khác mất rồi.\lĐể lần khác nhé?\p");
ALIGNED(4) const u8 gText_UR_NeedTwoMonsOfLevel30OrLower1[] = _("Muốn đấu thì bạn cần có\nhai POKéMON dưới\lLv. 30.\p");
ALIGNED(4) const u8 gText_UR_NeedTwoMonsOfLevel30OrLower2[] = _("Để đấu, bạn cần có hai\nPOKéMON dưới Lv. 30.\p");

ALIGNED(4) static const u8 sText_DeclineChatMale[] = _("Ồ, được thôi.\nLúc nào rảnh cứ ghé nhé!\p");
ALIGNED(4) static const u8 stext_DeclineChatFemale[] = _("Ồ…\nBạn ghé chơi lúc nào cũng được nhé.\p");

// Response from partner when player declines chat
const u8 *const gTexts_UR_DeclineChat[GENDER_COUNT] = {
    sText_DeclineChatMale,
    stext_DeclineChatFemale
};

ALIGNED(4) static const u8 sText_ChatDeclinedMale[] = _("Ồ, xin lỗi!\nGiờ mình không tiện lắm.\lĐể lần khác tán gẫu nhé.\p");
ALIGNED(4) static const u8 sText_ChatDeclinedFemale[] = _("Ôi, xin lỗi nhé.\nGiờ mình bận quá.\lĐể lần khác trò chuyện nhé.\p");

// Response from partner when they decline chat
const u8 *const gTexts_UR_ChatDeclined[GENDER_COUNT] = {
    sText_ChatDeclinedMale,
    sText_ChatDeclinedFemale
};

ALIGNED(4) static const u8 sText_YoureToughMale[] = _("Chà!\nBạn mạnh thật đấy!\p");
ALIGNED(4) static const u8 sText_UsedGoodMoveMale[] = _("Dùng chiêu đó à?\nChiến thuật hay đấy!\p");
ALIGNED(4) static const u8 sText_BattleSurpriseMale[] = _("Giỏi lắm!\nĐúng là mở mang tầm mắt!\p");
ALIGNED(4) static const u8 sText_SwitchedMonsMale[] = _("Ồ! Sao bạn lại dùng POKéMON\nđó trong tình huống này nhỉ?\p");
ALIGNED(4) static const u8 sText_YoureToughFemale[] = _("POKéMON đó…\nĐược nuôi dạy tốt thật đấy!\p");
ALIGNED(4) static const u8 sText_UsedGoodMoveFemale[] = _("Đúng rồi!\nGiờ phải dùng chiêu này chứ!\p");
ALIGNED(4) static const u8 sText_BattleSurpriseFemale[] = _("Tuyệt quá!\nHóa ra còn đấu được kiểu đó à?\p");
ALIGNED(4) static const u8 sText_SwitchedMonsFemale[] = _("Bạn đổi POKéMON đúng\nthời điểm quá!\p");

const u8 *const gTexts_UR_BattleReaction[GENDER_COUNT][4] = {
    {
        sText_YoureToughMale,
        sText_UsedGoodMoveMale,
        sText_BattleSurpriseMale,
        sText_SwitchedMonsMale
    }, {
        sText_YoureToughFemale,
        sText_UsedGoodMoveFemale,
        sText_BattleSurpriseFemale,
        sText_SwitchedMonsFemale
    }
};

ALIGNED(4) static const u8 sText_LearnedSomethingMale[] = _("À, ra vậy!\nHọc được nhiều điều ghê!\p");
ALIGNED(4) static const u8 sText_ThatsFunnyMale[] = _("Đừng nói chuyện cười nữa mà!\nMình cười đau cả bụng rồi!\p");
ALIGNED(4) static const u8 sText_RandomChatMale1[] = _("Ồ?\nCó chuyện như vậy à.\p");
ALIGNED(4) static const u8 sText_RandomChatMale2[] = _("Ừm ừm… Hả?\nÝ bạn là thế này à?\p");
ALIGNED(4) static const u8 sText_LearnedSomethingFemale[] = _("Thật vậy à?\nMình không biết đấy.\p");
ALIGNED(4) static const u8 sText_ThatsFunnyFemale[] = _("Ahaha!\nChuyện gì thế?\p");
ALIGNED(4) static const u8 sText_RandomChatFemale1[] = _("Đúng, chính xác là vậy!\nÝ mình là thế đấy.\p");
ALIGNED(4) static const u8 sText_RandomChatFemale2[] = _("Nói cách khác là…\nĐúng! Chính thế!\p");

const u8 *const gTexts_UR_ChatReaction[GENDER_COUNT][4] = {
    {
        sText_LearnedSomethingMale,
        sText_ThatsFunnyMale,
        sText_RandomChatMale1,
        sText_RandomChatMale2
    }, {
        sText_LearnedSomethingFemale,
        sText_ThatsFunnyFemale,
        sText_RandomChatFemale1,
        sText_RandomChatFemale2
    }
};

ALIGNED(4) static const u8 sText_ShowedTrainerCardMale1[] = _("Mình chỉ cho xem THẺ HUẤN LUYỆN VIÊN\nđể chào hỏi thôi mà.\p");
ALIGNED(4) static const u8 sText_ShowedTrainerCardMale2[] = _("Mong là sẽ hiểu bạn hơn!\p");
ALIGNED(4) static const u8 sText_ShowedTrainerCardFemale1[] = _("Bọn mình đang cho nhau xem\nTHẺ HUẤN LUYỆN VIÊN để làm quen.\p");
ALIGNED(4) static const u8 sText_ShowedTrainerCardFemale2[] = _("Rất vui được gặp bạn.\nNhớ giữ liên lạc nhé!\p");

const u8 *const gTexts_UR_TrainerCardReaction[GENDER_COUNT][2] = {
    {
        sText_ShowedTrainerCardMale1,
        sText_ShowedTrainerCardMale2
    }, {
        sText_ShowedTrainerCardFemale1,
        sText_ShowedTrainerCardFemale2
    }
};

ALIGNED(4) static const u8 sText_MaleTraded1[] = _("Yeah!\nĐây đúng là POKéMON mình muốn có!\p");
ALIGNED(4) static const u8 sText_MaleTraded2[] = _("Cuối cùng cũng đổi được POKéMON\nmình mong từ lâu rồi.\p");
ALIGNED(4) static const u8 sText_FemaleTraded1[] = _("Mình đang trao đổi POKéMON đây.\p");
ALIGNED(4) static const u8 sText_FemaleTraded2[] = _("Cuối cùng mình cũng đổi được\nPOKéMON mình muốn rồi!\p");

const u8 *const gTexts_UR_TradeReaction[GENDER_COUNT][4] = {
    {
        sText_MaleTraded1,
        sText_MaleTraded2
    }, {
        sText_FemaleTraded1,
        sText_FemaleTraded2
    }
};

const u8 gText_UR_XCheckedTradingBoard[] = _("{STR_VAR_1} đã xem\nBẢNG TRAO ĐỔI.\p");
ALIGNED(4) const u8 gText_UR_RegisterMonAtTradingBoard[] = _("Chào mừng đến BẢNG TRAO ĐỔI.\pBạn có thể đăng ký POKéMON\nđể đem đi trao đổi.\pBạn có muốn đăng ký một\nPOKéMON của mình không?");
ALIGNED(4) const u8 gText_UR_TradingBoardInfo[] = _("BẢNG TRAO ĐỔI dùng để đem\n"
                                                    "POKéMON ra trao đổi.\p"
                                                    "Bạn chỉ cần đăng ký một\n"
                                                    "POKéMON muốn trao đổi.\p"
                                                    "HUẤN LUYỆN VIÊN khác có thể đưa\n"
                                                    "POKéMON trong đội ra để đổi.\p"
                                                    "Mong bạn sẽ đăng ký POKéMON\n"
                                                    "và trao đổi với thật nhiều\l"
                                                    "HUẤN LUYỆN VIÊN khác.\p"
                                                    "Bạn có muốn đăng ký một\n"
                                                    "POKéMON của mình không?");
ALIGNED(4) static const u8 sText_ThankYouForRegistering[] = _("こうかんけいじばん の とうろくが\nかんりょう しました\pごりよう ありがとう\nございました！\p");
ALIGNED(4) static const u8 sText_NobodyHasRegistered[] = _("けいじばんに だれも ポケモンを\nとうろく していません\p\n");
ALIGNED(4) const u8 gText_UR_ChooseRequestedMonType[] = _("Hãy chọn hệ POKéMON\nmà bạn muốn đổi lấy.\n");
ALIGNED(4) const u8 gText_UR_WhichMonWillYouOffer[] = _("Bạn sẽ đưa POKéMON nào trong\nđội ra trao đổi?\p");
ALIGNED(4) const u8 gText_UR_RegistrationCanceled[] = _("Đã hủy đăng ký.\p");
ALIGNED(4) const u8 gText_UR_RegistraionCompleted[] = _("Đã đăng ký xong.\p");
ALIGNED(4) const u8 gText_UR_TradeCanceled[] = _("Đã hủy trao đổi.\p");
ALIGNED(4) const u8 gText_UR_CancelRegistrationOfMon[] = _("Hủy đăng ký\n{STR_VAR_1} Lv. {STR_VAR_2} của bạn?");
ALIGNED(4) const u8 gText_UR_CancelRegistrationOfEgg[] = _("Hủy đăng ký TRỨNG\ncủa bạn?");
ALIGNED(4) const u8 gText_UR_RegistrationCanceled2[] = _("Đã hủy đăng ký.\p");
ALIGNED(4) static const u8 sText_TradeTrainersWillBeListed[] = _("こうかんを きぼうしているひとを\nひょうじします");
ALIGNED(4) static const u8 sText_ChooseTrainerToTradeWith2[] = _("こうかん したい トレーナーを\nえらんで ください");
ALIGNED(4) const u8 gText_UR_AskTrainerToMakeTrade[] = _("Bạn có muốn đề nghị {STR_VAR_1}\ntrao đổi không?");
ALIGNED(4) static const u8 sText_AwaitingResponseFromTrainer2[] = _("……\nあいての へんじを まっています");
ALIGNED(4) static const u8 sText_NotRegisteredAMonForTrade[] = _("あなたが こうかんにだす\nポケモンが とうろくされていません\p");
ALIGNED(4) const u8 gText_UR_DontHaveTypeTrainerWants[] = _("Bạn không có POKéMON hệ {STR_VAR_2}\nmà {STR_VAR_1} muốn.\p");
ALIGNED(4) const u8 gText_UR_DontHaveEggTrainerWants[] = _("Bạn không có TRỨNG mà\n{STR_VAR_1} muốn.\p");

ALIGNED(4) static const u8 sText_PlayerCantTradeForYourMon[] = _("{STR_VAR_1} hiện không thể đổi\nPOKéMON của bạn.\p");
ALIGNED(4) static const u8 sText_CantTradeForPartnersMon[] = _("Bạn hiện không thể đổi\nPOKéMON của {STR_VAR_1}.\p");

// Unused
static const u8 *const sCantTradeMonTexts[] = {
    sText_PlayerCantTradeForYourMon,
    sText_CantTradeForPartnersMon
};

ALIGNED(4) const u8 gText_UR_TradeOfferRejected[] = _("Lời đề nghị trao đổi bị từ chối.\p");
ALIGNED(4) const u8 gText_UR_EggTrade[] = _("ĐỔI TRỨNG");
ALIGNED(4) const u8 gText_UR_ChooseJoinCancel[] = _("{DPAD_UPDOWN}CHỌN  {A_BUTTON}THAM GIA  {B_BUTTON}HỦY");
ALIGNED(4) const u8 gText_UR_ChooseTrainer[] = _("Hãy chọn HUẤN LUYỆN VIÊN.");
ALIGNED(4) static const u8 sText_ChooseTrainerSingleBattle[] = _("Hãy chọn HUẤN LUYỆN VIÊN\nđể đấu TRẬN ĐƠN.");
ALIGNED(4) static const u8 sText_ChooseTrainerDoubleBattle[] = _("Hãy chọn HUẤN LUYỆN VIÊN\nđể đấu TRẬN ĐÔI.");
ALIGNED(4) static const u8 sText_ChooseLeaderMultiBattle[] = _("Hãy chọn TRƯỞNG NHÓM\ncho TRẬN PHỐI HỢP.");
ALIGNED(4) static const u8 sText_ChooseTrainerToTradeWith[] = _("Hãy chọn HUẤN LUYỆN VIÊN\nđể trao đổi.");
ALIGNED(4) static const u8 sText_ChooseTrainerToShareWonderCards[] = _("Hãy chọn HUẤN LUYỆN VIÊN\nđang chia sẻ THẺ KỲ DIỆU.");
ALIGNED(4) static const u8 sText_ChooseTrainerToShareWonderNews[] = _("Hãy chọn HUẤN LUYỆN VIÊN\nđang chia sẻ TIN KỲ DIỆU.");
ALIGNED(4) static const u8 sText_ChooseLeaderPokemonJump[] = _("Nhảy cùng POKéMON tí hon!\nHãy chọn TRƯỞNG NHÓM.");
ALIGNED(4) static const u8 sText_ChooseLeaderBerryCrush[] = _("NGHIỀN QUẢ!\nHãy chọn TRƯỞNG NHÓM.");
ALIGNED(4) static const u8 sText_ChooseLeaderBerryPicking[] = _("DODRIO HÁI QUẢ!\nHãy chọn TRƯỞNG NHÓM.");

const u8 *const gTexts_UR_ChooseTrainer[] = {
    [LINK_GROUP_SINGLE_BATTLE] = sText_ChooseTrainerSingleBattle,
    [LINK_GROUP_DOUBLE_BATTLE] = sText_ChooseTrainerDoubleBattle,
    [LINK_GROUP_MULTI_BATTLE]  = sText_ChooseLeaderMultiBattle,
    [LINK_GROUP_TRADE]         = sText_ChooseTrainerToTradeWith,
    [LINK_GROUP_POKEMON_JUMP]  = sText_ChooseLeaderPokemonJump,
    [LINK_GROUP_BERRY_CRUSH]   = sText_ChooseLeaderBerryCrush,
    [LINK_GROUP_BERRY_PICKING] = sText_ChooseLeaderBerryPicking,
    [LINK_GROUP_WONDER_CARD]   = sText_ChooseTrainerToShareWonderCards,
    [LINK_GROUP_WONDER_NEWS]   = sText_ChooseTrainerToShareWonderNews
};

ALIGNED(4) const u8 gText_UR_SearchingForWirelessSystemWait[] = _("Đang tìm HỆ THỐNG LIÊN LẠC\nKHÔNG DÂY. Xin chờ...");
ALIGNED(4) static const u8 sText_MustHaveTwoMonsForDoubleBattle[] = _("ダブルバトルでは 2ひき いじょうの\nポケモンが ひつようです\p");
ALIGNED(4) const u8 gText_UR_AwaitingPlayersResponse[] = _("Đang chờ {STR_VAR_1} trả lời…");
ALIGNED(4) const u8 gText_UR_PlayerHasBeenAskedToRegisterYouPleaseWait[] = _("Đã đề nghị {STR_VAR_1} cho bạn\nvào nhóm. Xin chờ một chút.");
ALIGNED(4) const u8 gText_UR_AwaitingResponseFromWirelessSystem[] = _("Đang chờ phản hồi từ HỆ THỐNG\nLIÊN LẠC KHÔNG DÂY.");
ALIGNED(4) static const u8 sText_PleaseWaitForOtherTrainersToGather[] = _("ほかの さんかしゃが そろうまで\nしょうしょう おまちください");

ALIGNED(4) static const u8 sText_NoCardsSharedRightNow[] = _("Hiện có vẻ không có THẺ KỲ DIỆU\nnào được chia sẻ.");
ALIGNED(4) static const u8 sText_NoNewsSharedRightNow[] = _("Hiện có vẻ không có TIN KỲ DIỆU\nnào được chia sẻ.");

const u8 *const gTexts_UR_NoWonderShared[] = {
    sText_NoCardsSharedRightNow,
    sText_NoNewsSharedRightNow
};

ALIGNED(4) const u8 gText_UR_Battle[] = _("ĐẤU");
ALIGNED(4) const u8 gText_UR_Chat2[] = _("TÁN GẪU");
ALIGNED(4) const u8 gText_UR_Greetings[] = _("CHÀO HỎI");
ALIGNED(4) const u8 gText_UR_Exit[] = _("THOÁT");

ALIGNED(4) const u8 gText_UR_Exit2[] = _("THOÁT");
ALIGNED(4) const u8 gText_UR_Info[] = _("THÔNG TIN");
ALIGNED(4) const u8 gText_UR_NameWantedOfferLv[] = _("TÊN{CLEAR_TO 0x3C}MUỐN{CLEAR_TO 0x6E}ĐƯA RA{CLEAR_TO 0xC6}LV.");

ALIGNED(4) const u8 gText_UR_SingleBattle[] = _("TRẬN ĐƠN");
ALIGNED(4) const u8 gText_UR_DoubleBattle[] = _("TRẬN ĐÔI");
ALIGNED(4) const u8 gText_UR_MultiBattle[] = _("TRẬN PHỐI HỢP");
ALIGNED(4) const u8 gText_UR_PokemonTrades[] = _("TRAO ĐỔI POKéMON");
ALIGNED(4) const u8 gText_UR_Chat[] = _("TRÒ CHUYỆN");
ALIGNED(4) const u8 gText_UR_Cards[] = _("THẺ");
ALIGNED(4) const u8 gText_UR_WonderCards[] = _("THẺ KỲ DIỆU");
ALIGNED(4) const u8 gText_UR_WonderNews[] = _("TIN KỲ DIỆU");
ALIGNED(4) const u8 gText_UR_PokemonJump[] = _("POKéMON NHẢY");
ALIGNED(4) const u8 gText_UR_BerryCrush[] = _("NGHIỀN QUẢ");
ALIGNED(4) const u8 gText_UR_BerryPicking[] = _("DODRIO HÁI QUẢ");
ALIGNED(4) const u8 gText_UR_Search[] = _("TÌM KIẾM");
ALIGNED(4) const u8 gText_UR_SpinTrade[] = _("ぐるぐるこうかん");
ALIGNED(4) const u8 gText_UR_ItemTrade[] = _("アイテムトレード");

ALIGNED(4) static const u8 sText_ItsNormalCard[] = _("Đó là THẺ THƯỜNG.");
ALIGNED(4) static const u8 sText_ItsBronzeCard[] = _("Đó là THẺ ĐỒNG!");
ALIGNED(4) static const u8 sText_ItsCopperCard[] = _("Đó là THẺ ĐỒNG ĐỎ!");
ALIGNED(4) static const u8 sText_ItsSilverCard[] = _("Đó là THẺ BẠC!");
ALIGNED(4) static const u8 sText_ItsGoldCard[] = _("Đó là THẺ VÀNG!");

const u8 *const gTexts_UR_CardColor[] = {
    sText_ItsNormalCard,
    sText_ItsBronzeCard,
    sText_ItsCopperCard,
    sText_ItsSilverCard,
    sText_ItsGoldCard
};

ALIGNED(4) const u8 gText_UR_TrainerCardInfoPage1[] = _("Đây là THẺ HUẤN LUYỆN VIÊN của\n{DYNAMIC 0} {DYNAMIC 1}…\l{DYNAMIC 2}\pPOKéDEX: {DYNAMIC 3}\nTHỜI GIAN: {DYNAMIC 4}:{DYNAMIC 5}\p");
ALIGNED(4) const u8 gText_UR_TrainerCardInfoPage2[] = _("TRẬN: {DYNAMIC 0} THẮNG  {DYNAMIC 2} THUA\nTRAO ĐỔI:  {DYNAMIC 3} LẦN\p“{DYNAMIC 4} {DYNAMIC 5}\n{DYNAMIC 6} {DYNAMIC 7}”\p");
ALIGNED(4) static const u8 sText_GladToMeetYouMale[] = _("{DYNAMIC 1}: Rất vui được gặp bạn!{PAUSE 60}");
ALIGNED(4) static const u8 sText_GladToMeetYouFemale[] = _("{DYNAMIC 1}: Rất vui được làm quen!{PAUSE 60}");

const u8 *const gTexts_UR_GladToMeetYou[GENDER_COUNT] = {
    sText_GladToMeetYouMale,
    sText_GladToMeetYouFemale
};

ALIGNED(4) const u8 gText_UR_FinishedCheckingPlayersTrainerCard[] = _("Đã xem xong THẺ HUẤN LUYỆN VIÊN\ncủa {DYNAMIC 1}.{PAUSE 60}");
ALIGNED(4) static const u8 sText_CanceledReadingCard[] = _("Đã hủy đọc THẺ KỲ DIỆU.");

static const struct MysteryGiftClientCmd sClientScript_DynamicError[] = {
    {CLI_RECV, MG_LINKID_DYNAMIC_MSG},
    {CLI_COPY_MSG},
    {CLI_SEND_READY_END},
    {CLI_RETURN, CLI_MSG_BUFFER_FAILURE}
};

const struct MysteryGiftServerCmd gServerScript_ClientCanceledCard[] = {
    {SVR_LOAD_CLIENT_SCRIPT, PTR_ARG(sClientScript_DynamicError)},
    {SVR_SEND},
    {SVR_LOAD_MSG, PTR_ARG(sText_CanceledReadingCard)},
    {SVR_SEND},
    {SVR_RECV, MG_LINKID_READY_END},
    {SVR_RETURN, SVR_MSG_CLIENT_CANCELED}
};
