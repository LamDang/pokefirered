
ALIGNED(4) const u8 gText_UR_EmptyString[] = _("");
ALIGNED(4) const u8 gText_UR_Colon[] = _(":");
ALIGNED(4) const u8 gText_UR_ID[] = _("{ID}");
ALIGNED(4) const u8 gText_UR_PleaseStartOver[] = _("Vui lòng bắt đầu lại từ đầu.");
ALIGNED(4) const u8 gText_UR_WirelessSearchCanceled[] = _("Tìm kiếm HỆ THỐNG LIÊN LẠC\nBEEN TẠM DỪNG đã bị hủy.");
ALIGNED(4) static const u8 sText_AwaitingCommunucation2[] = _("ともだちからの れんらくを\nまっています");
ALIGNED(4) const u8 gText_UR_AwaitingCommunication[] = _("{STR_VAR_1}! Đang chờ\nliên lạc từ một người chơi khác.");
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

static const u8 sText_1PlayerNeeded[] = _("Cần 1 người chơi\nkông?");
static const u8 sText_2PlayersNeeded[] = _("Cần 2 người chơi\nkông?");
static const u8 sText_3PlayersNeeded[] = _("Cần 3 người chơi\nkông?");
static const u8 sText_4PlayersNeeded[] = _("あと4にん\nひつよう");
static const u8 sText_2PlayerMode[] = _("2-PLAYER\nMODE");
static const u8 sText_3PlayerMode[] = _("3-PLAYER\nMODE");
static const u8 sText_4PlayerMode[] = _("4-PLAYER\nMODE");
static const u8 sText_5PlayerMode[] = _("5-PLAYER\nMODE");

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

ALIGNED(4) const u8 gText_UR_BButtonCancel[] = _("{B_BUTTON}HỦY BỎ");
ALIGNED(4) static const u8 sText_SearchingForParticipants[] = _("ため\nさんかしゃ ぼしゅうちゅう です！");
ALIGNED(4) const u8 gText_UR_PlayerContactedYouForXAccept[] = _("{STR_VAR_2} đã liên hệ bạn để\n{STR_VAR_1}. Chấp nhận không?");
ALIGNED(4) const u8 gText_UR_PlayerContactedYouShareX[] = _("{STR_VAR_2} đã liên hệ bạn.\nBạn có muốn chia sẻ {STR_VAR_1} không?");
ALIGNED(4) const u8 gText_UR_PlayerContactedYouAddToMembers[] = _("{STR_VAR_2} đã liên hệ bạn.\nThêm vào danh sách thành viên không?");
ALIGNED(4) const u8 gText_UR_AreTheseMembersOK[] = _("{STR_VAR_1}!\nCác thành viên này có ổn không?");
ALIGNED(4) const u8 gText_UR_CancelModeWithTheseMembers[] = _("Hủy bỏ CHỈ {STR_VAR_1} MODE\nvới những thành viên này không?");
ALIGNED(4) const u8 gText_UR_AnOKWasSentToPlayer[] = _(“Một xác nhận \”OK\” đã được gửi\nđến {STR_VAR_1}.”);

ALIGNED(4) static const u8 sText_OtherTrainerUnavailableNow[] = _("TRAINER kia dường như không\nkhả dụng bây giờ…\p");
ALIGNED(4) static const u8 sText_CantTransmitTrainerTooFar[] = _("Bạn không thể truyền với một TRAINER\nở quá xa.\p");
ALIGNED(4) static const u8 sText_TrainersNotReadyYet[] = _("TRAINER kia chưa sẵn sàng.\p");

const u8 *const gTexts_UR_CantTransmitToTrainer[] = {
    sText_CantTransmitTrainerTooFar,
    sText_TrainersNotReadyYet
};

ALIGNED(4) const u8 gText_UR_ModeWithTheseMembersWillBeCanceled[] = _("CHỈ {STR_VAR_1} MODE với\nthành viên này sẽ bị hủy.{PAUSE 90}");
ALIGNED(4) static const u8 sText_MemberNoLongerAvailable[] = _("Có một thành viên không còn\nkhả dụng nữa.\p");

const u8 *const gTexts_UR_PlayerUnavailable[] = {
    sText_OtherTrainerUnavailableNow,
    sText_MemberNoLongerAvailable
};

ALIGNED(4) static const u8 sText_TrainerAppearsUnavailable[] = _("TRAINER kia dường như không\nkhả dụng…\p");
ALIGNED(4) const u8 gText_UR_PlayerSentBackOK[] = _(“{STR_VAR_1} đã gửi lại \”OK\”!”);
ALIGNED(4) const u8 gText_UR_PlayerOKdRegistration[] = _("{STR_VAR_1} đã xác nhận đăng ký của bạn là\nmột thành viên.");
ALIGNED(4) static const u8 sText_PlayerRepliedNo[] = _(“{STR_VAR_1} trả lời, \”Không…\”\p”);
ALIGNED(4) const u8 gText_UR_AwaitingOtherMembers[] = _("{STR_VAR_1}!\nĐang chờ các thành viên khác!");
ALIGNED(4) const u8 gText_UR_QuitBeingMember[] = _("Bạn có muốn ngừng làm thành viên không?");
ALIGNED(4) static const u8 sText_StoppedBeingMember[] = _("Bạn đã ngừng làm thành viên.\p");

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

ALIGNED(4) const u8 gText_UR_WirelessLinkEstablished[] = _("Liên kết HỆ THỐNG LIÊN LẠC\nBEEN TẠM DỪNG đã được thiết lập.");
ALIGNED(4) const u8 gText_UR_WirelessLinkDropped[] = _("Liên kết HỆ THỐNG LIÊN LẠC\nBEEN TẠM DỪNG đã bị mất…");
ALIGNED(4) const u8 gText_UR_LinkWithFriendDropped[] = _("Liên kết với bạn của bạn đã bị\nmất…");
ALIGNED(4) static const u8 sText_PlayerRepliedNo2[] = _(“{STR_VAR_1} trả lời, \”Không…\””);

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

ALIGNED(4) static const u8 sText_DoYouWantXMode[] = _("Bạn có muốn {STR_VAR_2}\nMODE?");
ALIGNED(4) static const u8 sText_DoYouWantXMode2[] = _("Bạn có muốn {STR_VAR_2}\nMODE?");

// Unused
static const u8 *const sDoYouWantModeTexts[] = {
    sText_DoYouWantXMode,
    sText_DoYouWantXMode2
};

ALIGNED(4) static const u8 sText_CommunicatingPleaseWait[] = _("はなしかけています…\nしょうしょう おまちください"); // Unused
ALIGNED(4) const u8 gText_UR_AwaitingPlayersResponseAboutTrade[] = _("Đang chờ phản hồi từ {STR_VAR_1}\nvề cuộc trao đổi…");

ALIGNED(4) static const u8 sText_Communicating[] = _("Đang liên lạc{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.\n{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.");
ALIGNED(4) static const u8 sText_CommunicatingWithPlayer[] = _("Đang liên lạc với {STR_VAR_1}{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.\n{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.");
ALIGNED(4) static const u8 sText_PleaseWaitAWhile[] = _("Vui lòng đợi một lúc{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.\n{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.{PAUSE 15}.");

const u8 *const gTexts_UR_CommunicatingWait[] = {
    sText_Communicating,
    sText_CommunicatingWithPlayer,
    sText_PleaseWaitAWhile
};

ALIGNED(4) static const u8 sText_HiDoSomethingMale[] = _("Chào! Có điều gì bạn\nmuốn làm không?");
ALIGNED(4) static const u8 sText_HiDoSomethingFemale[] = _("Xin chào!\nBạn có muốn làm điều gì không?");
ALIGNED(4) static const u8 sText_HiDoSomethingAgainMale[] = _("{STR_VAR_1}: Chào, gặp bạn lại!\nBạn muốn làm gì lần này?");
ALIGNED(4) static const u8 sText_HiDoSomethingAgainFemale[] = _("{STR_VAR_1}: Ôi! {PLAYER}, chào!\nBạn có muốn làm điều gì không?");

const u8 *const gTexts_UR_HiDoSomething[][GENDER_COUNT] = {
    {
        sText_HiDoSomethingMale,
        sText_HiDoSomethingFemale
    }, {
        sText_HiDoSomethingAgainMale,
        sText_HiDoSomethingAgainFemale
    }
};

ALIGNED(4) static const u8 sText_DoSomethingMale[] = _("Bạn muốn làm điều gì không?");
ALIGNED(4) static const u8 sText_DoSomethingFemale[] = _("Bạn có muốn làm điều gì không?");
ALIGNED(4) static const u8 sText_DoSomethingAgainMale[] = _("{STR_VAR_1}: Bạn muốn làm gì\nbây giờ?");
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

ALIGNED(4) static const u8 sText_AwaitingResponseFromTrainer[] = _("Đang chờ phản hồi từ\nTRAINER kia…");
ALIGNED(4) static const u8 sText_AwaitingResponseFromPlayer[] = _("Đang chờ phản hồi từ\n{STR_VAR_1}…");

const u8 *const gTexts_UR_AwaitingResponse[] = {
    sText_AwaitingResponseFromTrainer,
    sText_AwaitingResponseFromPlayer
};

ALIGNED(4) static const u8 sText_AwaitingResponseCancelBButton[] = _("あいての ていあんを まっています\nビーボタンで キャンセル");

ALIGNED(4) const u8 gText_UR_ShowTrainerCard[] = _("TRAINER kia đã cho bạn xem\nTRAINER CARD của họ.\pBạn có muốn cho xem\nTRAINER CARD của bạn không?");
ALIGNED(4) const u8 gText_UR_BattleChallenge[] = _("TRAINER kia thách bạn\nđấu trường.\pBạn có chấp nhận lời thách\nđấu không?");
ALIGNED(4) const u8 gText_UR_ChatInvitation[] = _("TRAINER kia mời bạn\ntrò chuyện.\pBạn có chấp nhận lời mời\ntrò chuyện không?");
ALIGNED(4) const u8 gText_UR_OfferToTradeMon[] = _("Có lời đề nghị trao đổi\nPokémon Lv. {DYNAMIC 0} {DYNAMIC 1} của bạn\pin đổi lấy\nLv. {DYNAMIC 2} {DYNAMIC 3}.\pBạn có chấp nhận lời đề nghị\ntrao đổi này không?");
ALIGNED(4) const u8 gText_UR_OfferToTradeEgg[] = _("Có lời đề nghị trao đổi\nQUẢ ĐỂ LẠI của bạn.\lBạn có chấp nhận lời đề nghị trao đổi này không?");
ALIGNED(4) const u8 gText_UR_ChatDropped[] = _("Trò chuyện đã bị dừng.\p");
ALIGNED(4) const u8 gText_UR_OfferDeclined1[] = _("Bạn đã từ chối lời đề nghị.\p");
ALIGNED(4) const u8 gText_UR_OfferDeclined2[] = _("Bạn đã từ chối lời đề nghị.\p");
ALIGNED(4) const u8 gText_UR_ChatEnded[] = _("Trò chuyện đã kết thúc.\p");

// Unused
static const u8 *const sInvitationTexts[] = {
    gText_UR_ShowTrainerCard,
    gText_UR_BattleChallenge,
    gText_UR_ChatInvitation,
    gText_UR_OfferToTradeMon
};

ALIGNED(4) static const u8 sText_JoinChatMale[] = _("Ôi, này! Chúng tôi đang trò chuyện.\nBạn có muốn tham gia không?");
ALIGNED(4) static const u8 sText_PlayerJoinChatMale[] = _("{STR_VAR_1}: Này, {PLAYER}!\nChúng tôi đang trò chuyện.\lBạn có muốn tham gia không?");
ALIGNED(4) static const u8 sText_JoinChatFemale[] = _("Ôi, chào! Chúng tôi đang trò chuyện.\nBạn có muốn tham gia không?");
ALIGNED(4) static const u8 sText_PlayerJoinChatFemale[] = _("{STR_VAR_1}: Ôi, chào, {PLAYER}!\nChúng tôi đang trò chuyện.\lBạn có muốn tham gia không?");

const u8 *const gTexts_UR_JoinChat[][GENDER_COUNT] = {
    {
        sText_JoinChatMale,
        sText_JoinChatFemale
    }, {
        sText_PlayerJoinChatMale,
        sText_PlayerJoinChatFemale
    }
};

ALIGNED(4) const u8 gText_UR_TrainerAppearsBusy[] = _(“……\nTRAINER này dường như đang bận…\p”);
ALIGNED(4) static const u8 sText_WaitForBattleMale[] = _(“Một trận đấu hả?\nĐược rồi, cho tôi một chút thời gian.”);
ALIGNED(4) static const u8 sText_WaitForChatMale[] = _(“Bạn muốn trò chuyện hả?\nĐược rồi, chỉ cần đợi chút đã.”);
ALIGNED(4) static const u8 sText_ShowTrainerCardMale[] = _(“Chắc chắn! Như “Lời chào của tôi,”\nđây là TRAINER CARD của tôi.”);
ALIGNED(4) static const u8 sText_WaitForBattleFemale[] = _(“Một trận đấu? Tất nhiên, nhưng tôi cần\nthời gian để chuẩn bị.”);
ALIGNED(4) static const u8 sText_WaitForChatFemale[] = _(“Bạn muốn trò chuyện?\nĐược rồi, nhưng vui lòng đợi chút.”);
ALIGNED(4) static const u8 sText_ShowTrainerCardFemale[] = _(“Để giới thiệu bản thân, tôi sẽ cho bạn xem\nTRAINER CARD của tôi.”);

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
ALIGNED(4) static const u8 sText_DoneWaitingBattleMale[] = _("Cảm ơn bạn đã chờ!\nHãy bắt đầu trận đấu của chúng ta!{PAUSE 60}");
ALIGNED(4) static const u8 sText_DoneWaitingChatMale[] = _("Được rồi!\nHãy trò chuyện!{PAUSE 60}");
ALIGNED(4) static const u8 sText_DoneWaitingBattleFemale[] = _("Xin lỗi vì đã làm bạn chờ!\nHãy bắt đầu!{PAUSE 60}");
ALIGNED(4) static const u8 sText_DoneWaitingChatFemale[] = _("Xin lỗi vì đã làm bạn chờ!\nHãy trò chuyện.{PAUSE 60}");
ALIGNED(4) static const u8 sText_TradeWillBeStarted[] = _("Cuộc trao đổi sẽ bắt đầu.{PAUSE 60}");
ALIGNED(4) static const u8 sText_BattleWillBeStarted[] = _("Trận đấu sẽ bắt đầu.{PAUSE 60}");
ALIGNED(4) static const u8 sText_EnteringChat[] = _("Đang vào trò chuyện…{PAUSE 60}");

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

ALIGNED(4) static const u8 sText_BattleDeclinedMale[] = _("Xin lỗi! POKéMON của tôi dường như\nđang không cảm thấy khỏe lắm.\lHãy để tôi chiến đấu với bạn lần khác.\p");
ALIGNED(4) static const u8 sText_BattleDeclinedFemale[] = _("Tôi thực sự xin lỗi, nhưng POKéMON\nđang không cảm thấy khỏe…\pHãy chiến đấu vào lần khác.\p");

const u8 *const gTexts_UR_BattleDeclined[GENDER_COUNT] = {
    sText_BattleDeclinedMale,
    sText_BattleDeclinedFemale
};

ALIGNED(4) static const u8 sText_ShowTrainerCardDeclinedMale[] = _("Hả? TRAINER CARD của tôi…\nNó đi đâu rồi?\lXin lỗi! Tôi sẽ cho bạn xem lần khác!\p");
ALIGNED(4) static const u8 sText_ShowTrainerCardDeclinedFemale[] = _("Ồ? TRAINER CARD của tôi ở đâu rồi…\nlại?\lXin lỗi! Tôi sẽ cho bạn xem sau!\p");

const u8 *const gTexts_UR_ShowTrainerCardDeclined[GENDER_COUNT] = {
    sText_ShowTrainerCardDeclinedMale,
    sText_ShowTrainerCardDeclinedFemale
};

ALIGNED(4) static const u8 sText_IfYouWantToDoSomethingMale[] = _("Nếu bạn muốn làm gì đó với tôi,\nhãy gọi tôi!\p");
ALIGNED(4) static const u8 sText_IfYouWantToDoSomethingFemale[] = _("Nếu bạn muốn làm gì đó với tôi,\nđừng ngại.\p");

const u8 *const gTexts_UR_IfYouWantToDoSomething[GENDER_COUNT] = {
    sText_IfYouWantToDoSomethingMale,
    sText_IfYouWantToDoSomethingFemale
};

ALIGNED(4) const u8 gText_UR_TrainerBattleBusy[] = _("Ối! Xin lỗi, nhưng tôi phải làm\ncái gì đó khác.\lLần khác, được không?\p");
ALIGNED(4) const u8 gText_UR_NeedTwoMonsOfLevel30OrLower1[] = _("Nếu bạn muốn chiến đấu, bạn cần\nhai POKéMON dưới mức\lLv. 30.\p");
ALIGNED(4) const u8 gText_UR_NeedTwoMonsOfLevel30OrLower2[] = _("Để chiến đấu, bạn cần hai\nPOKéMON dưới mức Lv. 30.\p");

ALIGNED(4) static const u8 sText_DeclineChatMale[] = _("Ồ, được rồi.\nHãy đến thăm tôi bất cứ lúc nào, được không?\p");
ALIGNED(4) static const u8 stext_DeclineChatFemale[] = _("Ồ…\nHãy đến thăm tôi bất cứ lúc nào.\p");

// Response from partner when player declines chat
const u8 *const gTexts_UR_DeclineChat[GENDER_COUNT] = {
    sText_DeclineChatMale,
    stext_DeclineChatFemale
};

ALIGNED(4) static const u8 sText_ChatDeclinedMale[] = _("Ồ, xin lỗi!\nTôi không thể ngay bây giờ.\lHãy trò chuyện lần khác.\p");
ALIGNED(4) static const u8 sText_ChatDeclinedFemale[] = _("Ồ, tôi xin lỗi.\nTôi có quá nhiều việc phải làm.\lHãy trò chuyện lần khác.\p");

// Response from partner when they decline chat
const u8 *const gTexts_UR_ChatDeclined[GENDER_COUNT] = {
    sText_ChatDeclinedMale,
    sText_ChatDeclinedFemale
};

ALIGNED(4) static const u8 sText_YoureToughMale[] = _("Ôi!\nTôi có thể thấy bạn khá mạnh mẽ!\p");
ALIGNED(4) static const u8 sText_UsedGoodMoveMale[] = _("Bạn dùng nước đó?\nĐó là chiến lược tốt!\p");
ALIGNED(4) static const u8 sText_BattleSurpriseMale[] = _("Tốt lắm!\nĐó là một bất ngờ!\p");
ALIGNED(4) static const u8 sText_SwitchedMonsMale[] = _("Ồ! Làm thế nào bạn dùng được\nPOKéMON đó trong tình huống này?\p");
ALIGNED(4) static const u8 sText_YoureToughFemale[] = _("POKéMON đó…\nNó được nuôi rất tốt!\p");
ALIGNED(4) static const u8 sText_UsedGoodMoveFemale[] = _("Đó là nó!\nĐây là nước đúng rồi!\p");
ALIGNED(4) static const u8 sText_BattleSurpriseFemale[] = _("Tuyệt vời!\nBạn có thể chiến đấu như thế?\p");
ALIGNED(4) static const u8 sText_SwitchedMonsFemale[] = _("Bạn có thời điểm hoàn hảo để\nthay đổi POKéMON!\p");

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

ALIGNED(4) static const u8 sText_LearnedSomethingMale[] = _("Ồ, tôi hiểu!\nĐây là rất bổ ích!\p");
ALIGNED(4) static const u8 sText_ThatsFunnyMale[] = _("Đừng nói gì hài hước nữa!\nTôi đau từ cười!\p");
ALIGNED(4) static const u8 sText_RandomChatMale1[] = _("Ồ?\nCó chuyện như thế xảy ra.\p");
ALIGNED(4) static const u8 sText_RandomChatMale2[] = _("Hmhm… Gì?\nVậy là bạn đang nói gì?\p");
ALIGNED(4) static const u8 sText_LearnedSomethingFemale[] = _("Vậy à?\nTôi không biết điều đó.\p");
ALIGNED(4) static const u8 sText_ThatsFunnyFemale[] = _("Aha!\nĐó là về cái gì?\p");
ALIGNED(4) static const u8 sText_RandomChatFemale1[] = _("Đúng, đó chính xác là nó!\nĐó là những gì tôi muốn nói.\p");
ALIGNED(4) static const u8 sText_RandomChatFemale2[] = _("Nói cách khác…\nCó! Đó là đúng!\p");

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

ALIGNED(4) static const u8 sText_ShowedTrainerCardMale1[] = _("Tôi chỉ đang cho xem TRAINER CARD\ncủa tôi như một cách chào hỏi.\p");
ALIGNED(4) static const u8 sText_ShowedTrainerCardMale2[] = _("Tôi hy vọng tôi có thể hiểu bạn hơn!\p");
ALIGNED(4) static const u8 sText_ShowedTrainerCardFemale1[] = _("Chúng tôi đang cho xem\nTRAINER CARDS của mình để làm quen.\p");
ALIGNED(4) static const u8 sText_ShowedTrainerCardFemale2[] = _("Rất vui được gặp bạn.\nHãy thường xuyên ghé thăm!\p");

const u8 *const gTexts_UR_TrainerCardReaction[GENDER_COUNT][2] = {
    {
        sText_ShowedTrainerCardMale1,
        sText_ShowedTrainerCardMale2
    }, {
        sText_ShowedTrainerCardFemale1,
        sText_ShowedTrainerCardFemale2
    }
};

ALIGNED(4) static const u8 sText_MaleTraded1[] = _("Yeahah!\nTôi thực sự muốn POKéMON này!\p");
ALIGNED(4) static const u8 sText_MaleTraded2[] = _("Cuối cùng, một lần trao đổi đã giúp tôi\nđạt được POKéMON tôi muốn từ lâu.\p");
ALIGNED(4) static const u8 sText_FemaleTraded1[] = _("Tôi đang trao đổi POKéMON ngay bây giờ.\p");
ALIGNED(4) static const u8 sText_FemaleTraded2[] = _("Cuối cùng tôi cũng có được\nPOKéMON tôi muốn bằng cách trao đổi!\p");

const u8 *const gTexts_UR_TradeReaction[GENDER_COUNT][4] = {
    {
        sText_MaleTraded1,
        sText_MaleTraded2
    }, {
        sText_FemaleTraded1,
        sText_FemaleTraded2
    }
};

const u8 gText_UR_XCheckedTradingBoard[] = _("{STR_VAR_1} đã kiểm tra\nTRADING BOARD.\p");
ALIGNED(4) const u8 gText_UR_RegisterMonAtTradingBoard[] = _("Chào mừng đến TRADING BOARD.\pBạn có thể đăng ký POKéMON của mình\nvà đề nghị trao đổi nó.\pBạn có muốn đăng ký một trong\nPOKéMON của bạn không?");
ALIGNED(4) const u8 gText_UR_TradingBoardInfo[] = _("TRADING BOARD này được sử dụng để\n"
                                                    "đề nghị trao đổi POKéMON.\p"
                                                    "Tất cả những gì bạn cần làm là đăng ký\n"
                                                    "POKéMON để giao dịch.\p"
                                                    "Những TRAINER khác có thể đưa ra một đội\n"
                                                    "POKéMON để trao đổi.\p"
                                                    "Chúng tôi hy vọng bạn sẽ đăng ký POKéMON\n"
                                                    "và giao dịch chúng với nhiều, nhiều\l"
                                                    "TRAINER khác.\p"
                                                    "Bạn có muốn đăng ký một trong\n"
                                                    "những POKéMON của bạn không?");
ALIGNED(4) static const u8 sText_ThankYouForRegistering[] = _("こうかんけいじばん の とうろくが\nかんりょう しました\pごりよう ありがとう\nございました！\p");
ALIGNED(4) static const u8 sText_NobodyHasRegistered[] = _("けいじばんに だれも ポケモンを\nとうろく していません\p\n");
ALIGNED(4) const u8 gText_UR_ChooseRequestedMonType[] = _("Vui lòng chọn loại POKéMON\nmà bạn muốn trong giao dịch.\n");
ALIGNED(4) const u8 gText_UR_WhichMonWillYouOffer[] = _("POKéMON nào từ đội của bạn sẽ\nbạn đưa ra để giao dịch?\p");
ALIGNED(4) const u8 gText_UR_RegistrationCanceled[] = _("Đăng ký đã bị hủy.\p");
ALIGNED(4) const u8 gText_UR_RegistraionCompleted[] = _("Đăng ký đã hoàn tất.\p");
ALIGNED(4) const u8 gText_UR_TradeCanceled[] = _("Giao dịch đã bị hủy.\p");
ALIGNED(4) const u8 gText_UR_CancelRegistrationOfMon[] = _("Hủy đăng ký {STR_VAR_1} cấp\nLv. {STR_VAR_2} của bạn?");
ALIGNED(4) const u8 gText_UR_CancelRegistrationOfEgg[] = _("Hủy đăng ký EGG của bạn?\n");
ALIGNED(4) const u8 gText_UR_RegistrationCanceled2[] = _("Đăng ký đã bị hủy.\p");
ALIGNED(4) static const u8 sText_TradeTrainersWillBeListed[] = _("こうかんを きぼうしているひとを\nひょうじします");
ALIGNED(4) static const u8 sText_ChooseTrainerToTradeWith2[] = _("こうかん したい トレーナーを\nえらんで ください");
ALIGNED(4) const u8 gText_UR_AskTrainerToMakeTrade[] = _("Bạn có muốn yêu cầu {STR_VAR_1}\ngiao dịch không?");
ALIGNED(4) static const u8 sText_AwaitingResponseFromTrainer2[] = _("……\nあいての へんじを まっています");
ALIGNED(4) static const u8 sText_NotRegisteredAMonForTrade[] = _("あなたが こうかんにだす\nポケモンが とうろくされていません\p");
ALIGNED(4) const u8 gText_UR_DontHaveTypeTrainerWants[] = _("Bạn không có POKéMON loại {STR_VAR_2}\nmà {STR_VAR_1} muốn.\p");
ALIGNED(4) const u8 gText_UR_DontHaveEggTrainerWants[] = _("Bạn không có EGG mà\n{STR_VAR_1} muốn.\p");

ALIGNED(4) static const u8 sText_PlayerCantTradeForYourMon[] = _("{STR_VAR_1} không thể giao dịch\nPOKéMON của bạn ngay bây giờ.\p");
ALIGNED(4) static const u8 sText_CantTradeForPartnersMon[] = _("Bạn không thể giao dịch\nPOKéMON của {STR_VAR_1} ngay bây giờ.\p");

// Unused
static const u8 *const sCantTradeMonTexts[] = {
    sText_PlayerCantTradeForYourMon,
    sText_CantTradeForPartnersMon
};

ALIGNED(4) const u8 gText_UR_TradeOfferRejected[] = _("Đề nghị giao dịch của bạn bị từ chối.\p");
ALIGNED(4) const u8 gText_UR_EggTrade[] = _("GIAO DỊCH EGG");
ALIGNED(4) const u8 gText_UR_ChooseJoinCancel[] = _("{DPAD_UPDOWN}CHỌN  {A_BUTTON}THAM GIA  {B_BUTTON}HỦY");
ALIGNED(4) const u8 gText_UR_ChooseTrainer[] = _("Vui lòng chọn một TRAINER.");
ALIGNED(4) static const u8 sText_ChooseTrainerSingleBattle[] = _("Vui lòng chọn một TRAINER cho\nMATCH ĐƠN.");
ALIGNED(4) static const u8 sText_ChooseTrainerDoubleBattle[] = _("Vui lòng chọn một TRAINER cho\nMATCH ĐÔI.");
ALIGNED(4) static const u8 sText_ChooseLeaderMultiBattle[] = _("Vui lòng chọn NHÂN VẬT CHỦ ĐẠO\ncho MATCH ĐA NGƯỜI CHƠI.");
ALIGNED(4) static const u8 sText_ChooseTrainerToTradeWith[] = _("Vui lòng chọn TRAINER để\ngiao dịch với.");
ALIGNED(4) static const u8 sText_ChooseTrainerToShareWonderCards[] = _("Vui lòng chọn TRAINER đang\nchia sẻ WONDER CARDS.");
ALIGNED(4) static const u8 sText_ChooseTrainerToShareWonderNews[] = _("Vui lòng chọn TRAINER đang\nchia sẻ WONDER NEWS.");
ALIGNED(4) static const u8 sText_ChooseLeaderPokemonJump[] = _("Nhảy với mini POKéMON!\nVui lòng chọn NHÂN VẬT CHỦ ĐẠO.");
ALIGNED(4) static const u8 sText_ChooseLeaderBerryCrush[] = _("BERRY CRUSH!\nVui lòng chọn NHÂN VẬT CHỦ ĐẠO.");
ALIGNED(4) static const u8 sText_ChooseLeaderBerryPicking[] = _("DODRIO HÁI BERRY!\nVui lòng chọn NHÂN VẬT CHỦ ĐẠO.");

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

ALIGNED(4) const u8 gText_UR_SearchingForWirelessSystemWait[] = _("Đang tìm kiếm HỆ THỐNG\nGIAO TIẾP KHÔNG DÂY. Vui lòng chờ...");
ALIGNED(4) static const u8 sText_MustHaveTwoMonsForDoubleBattle[] = _("ダブルバトルでは 2ひき いじょうの\nポケモンが ひつようです\p");
ALIGNED(4) const u8 gText_UR_AwaitingPlayersResponse[] = _("Đợi phản hồi từ {STR_VAR_1}…");
ALIGNED(4) const u8 gText_UR_PlayerHasBeenAskedToRegisterYouPleaseWait[] = _("{STR_VAR_1} đã được yêu cầu đăng ký\nbạn làm thành viên. Vui lòng chờ.");
ALIGNED(4) const u8 gText_UR_AwaitingResponseFromWirelessSystem[] = _("Đợi phản hồi từ\nHỆ THỐNG GIAO TIẾP KHÔNG DÂY.");
ALIGNED(4) static const u8 sText_PleaseWaitForOtherTrainersToGather[] = _("ほかの さんかしゃが そろうまで\nしょうしょう おまちください");

ALIGNED(4) static const u8 sText_NoCardsSharedRightNow[] = _("Dường như không có CARDS nào được chia sẻ\nngay bây giờ.");
ALIGNED(4) static const u8 sText_NoNewsSharedRightNow[] = _("Dường như không có NEWS nào được chia sẻ\nngay bây giờ.");

const u8 *const gTexts_UR_NoWonderShared[] = {
    sText_NoCardsSharedRightNow,
    sText_NoNewsSharedRightNow
};

ALIGNED(4) const u8 gText_UR_Battle[] = _("MATCH");
ALIGNED(4) const u8 gText_UR_Chat2[] = _("TRÒ CHUYỆN");
ALIGNED(4) const u8 gText_UR_Greetings[] = _("LỜI CHÀO");
ALIGNED(4) const u8 gText_UR_Exit[] = _("THOÁT");

ALIGNED(4) const u8 gText_UR_Exit2[] = _("THOÁT");
ALIGNED(4) const u8 gText_UR_Info[] = _("THÔNG TIN");
ALIGNED(4) const u8 gText_UR_NameWantedOfferLv[] = _("TÊN{CLEAR_TO 0x3C}MUỐN{CLEAR_TO 0x6E}ĐUA{CLEAR_TO 0xC6}CẤP.");

ALIGNED(4) const u8 gText_UR_SingleBattle[] = _("MATCH ĐƠN");
ALIGNED(4) const u8 gText_UR_DoubleBattle[] = _("MATCH ĐÔI");
ALIGNED(4) const u8 gText_UR_MultiBattle[] = _("MATCH ĐA NGƯỜI CHƠI");
ALIGNED(4) const u8 gText_UR_PokemonTrades[] = _("GIAO DỊCH POKéMON");
ALIGNED(4) const u8 gText_UR_Chat[] = _("TRÒ CHUYỆN");
ALIGNED(4) const u8 gText_UR_Cards[] = _("THẻ");
ALIGNED(4) const u8 gText_UR_WonderCards[] = _("WONDER THẻ");
ALIGNED(4) const u8 gText_UR_WonderNews[] = _("WONDER TIN TỨC");
ALIGNED(4) const u8 gText_UR_PokemonJump[] = _("POKéMON NHẢY");
ALIGNED(4) const u8 gText_UR_BerryCrush[] = _("BERRY CRUSH");
ALIGNED(4) const u8 gText_UR_BerryPicking[] = _("HÁI BERRY");
ALIGNED(4) const u8 gText_UR_Search[] = _("TÌM KIẾM");
ALIGNED(4) const u8 gText_UR_SpinTrade[] = _("ぐるぐるこうかん");
ALIGNED(4) const u8 gText_UR_ItemTrade[] = _("アイテムトレード");

ALIGNED(4) static const u8 sText_ItsNormalCard[] = _("Đó là một THẺ BÌNH THƯỜNG.");
ALIGNED(4) static const u8 sText_ItsBronzeCard[] = _("Đó là một THẺ ĐỒNG!");
ALIGNED(4) static const u8 sText_ItsCopperCard[] = _("Đó là một THẺ ĐỒNG!");
ALIGNED(4) static const u8 sText_ItsSilverCard[] = _("Đó là một THẺ BẠC!");
ALIGNED(4) static const u8 sText_ItsGoldCard[] = _("Đó là một THẺ VÀNG!");

const u8 *const gTexts_UR_CardColor[] = {
    sText_ItsNormalCard,
    sText_ItsBronzeCard,
    sText_ItsCopperCard,
    sText_ItsSilverCard,
    sText_ItsGoldCard
};

ALIGNED(4) const u8 gText_UR_TrainerCardInfoPage1[] = _("Đây là THẺ TRAINER của {DYNAMIC 0} {DYNAMIC 1}…\l{DYNAMIC 2}\pPOKéDEX: {DYNAMIC 3}\nGIỜ:    {DYNAMIC 4}:{DYNAMIC 5}\p");
ALIGNED(4) const u8 gText_UR_TrainerCardInfoPage2[] = _(“MATCH: {DYNAMIC 0} CHIẾN THẮNG  {DYNAMIC 2} THUA\nGIAO DỊCH:  {DYNAMIC 3} LẦN\p”{DYNAMIC 4} {DYNAMIC 5}\n{DYNAMIC 6} {DYNAMIC 7}”\p”);
ALIGNED(4) static const u8 sText_GladToMeetYouMale[] = _("{DYNAMIC 1}: Vui vẻ khi gặp bạn!{PAUSE 60}");
ALIGNED(4) static const u8 sText_GladToMeetYouFemale[] = _("{DYNAMIC 1}: Vui vẻ khi gặp bạn!{PAUSE 60}");

const u8 *const gTexts_UR_GladToMeetYou[GENDER_COUNT] = {
    sText_GladToMeetYouMale,
    sText_GladToMeetYouFemale
};

ALIGNED(4) const u8 gText_UR_FinishedCheckingPlayersTrainerCard[] = _("Đã kiểm tra xong THẺ TRAINER của {DYNAMIC 1}.{PAUSE 60}\n");
ALIGNED(4) static const u8 sText_CanceledReadingCard[] = _("Đã hủy đọc THẺ.");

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
