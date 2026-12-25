.equ GAVE_PROFILE,  VAR_TEMP_1

MysteryEventClub_EventScript_Woman::
	lock
	faceplayer
	goto_if_eq GAVE_PROFILE, TRUE, EventScript_AlreadyGaveProfile
	goto_if_set FLAG_SYS_SET_TRAINER_CARD_PROFILE, EventScript_GivenProfileBefore
	msgbox Text_IdLoveToHearYourProfile
	goto EventScript_AskForProfile
	end

EventScript_AlreadyGaveProfile:
	msgbox Text_TellMoreNextTime
	release
	end

EventScript_AskForProfile:
	message Text_TellMeWhatsYourProfile
	waitmessage
	multichoice 18, 6, MULTICHOICE_YES_NO_INFO_2, FALSE
	switch VAR_RESULT
	case 0, EventScript_AcceptGiveProfile
	case 1, EventScript_DeclineGiveProfile
	case 2, EventScript_ProfileInfo
	case SCR_MENU_CANCEL, EventScript_DeclineGiveProfile
	end

EventScript_ProfileInfo:
	msgbox Text_ExplainProfile
	goto EventScript_AskForProfile
	end

EventScript_AcceptGiveProfile:
	msgbox Text_WhatsYourProfile
	closemessage
	goto EventScript_GiveProfile
	end

EventScript_CancelGiveProfile:
	msgbox Text_DecidedNotTo
	release
	end

EventScript_GaveProfile:
	setvar GAVE_PROFILE, TRUE
	setvar VAR_0x8004, 0
	special ShowEasyChatMessage
	waitmessage
	delay 80
	msgbox Text_ProfileSaysSomethingAboutYou
	release
	end

EventScript_DeclineGiveProfile:
	msgbox Text_DontBeLikeThat
	release
	end

EventScript_GivenProfileBefore:
	msgbox Text_HiWeMeetAgain
	goto EventScript_AskForNewProfile
	end

EventScript_AskForNewProfile:
	message Text_ChangeYourProfile
	waitmessage
	multichoice 18, 6, MULTICHOICE_YES_NO_INFO_2, FALSE
	switch VAR_RESULT
	case 0, EventScript_AcceptGiveNewProfile
	case 1, EventScript_DeclineGiveNewProfile
	case 2, EventScript_ProfileInfo2
	case SCR_MENU_CANCEL, EventScript_DeclineGiveNewProfile
	end

EventScript_ProfileInfo2:
	msgbox Text_ExplainProfile
	goto EventScript_AskForNewProfile
	end

EventScript_AcceptGiveNewProfile:
	msgbox Text_WhatAreYouLikeNow
	closemessage
	goto EventScript_GiveProfile
	end

EventScript_DeclineGiveNewProfile:
	msgbox Text_LikeProfileWayItIs
	release
	end

EventScript_GaveSpecialProfile:
	setvar GAVE_PROFILE, TRUE
	setvar VAR_0x8004, 0
	special ShowEasyChatMessage
	waitmessage
	delay 80
	msgbox Text_HeardThatBefore
	release
	end

EventScript_GiveProfile:
	setvar VAR_0x8004, EASY_CHAT_TYPE_PROFILE
	call Common_ShowEasyChatScreen
	lock
	faceplayer
	goto_if_eq VAR_0x8004, 0, EventScript_GaveSpecialProfile
	goto_if_eq VAR_RESULT, FALSE, EventScript_CancelGiveProfile
	goto_if_eq VAR_RESULT, TRUE, EventScript_GaveProfile
	end

Text_IdLoveToHearYourProfile:
#ifdef VIETNAMESE
	.string "Chào em, rất vui được gặp em!\p"
	.string "…Sao em lạnh lùng thế?\n"
	.string "Chào lại chị một tiếng chứ?\p"
	.string "Nào, kể cho chị nghe\n"
	.string "về em đi.\p"
	.string "Chị rất muốn biết hồ sơ của em!$"
#else
	.string "Hi, glad to meet you!\p"
	.string "…That's unfriendly of you.\n"
	.string "How about saying hi back?\p"
	.string "So, come on, tell me about\n"
	.string "yourself.\p"
	.string "I'd love to hear your profile!$"
#endif

Text_TellMeWhatsYourProfile:
#ifdef VIETNAMESE
	.string "Kể điều gì hay ho về em đi.\n"
	.string "Hồ sơ của em thế nào?$"
#else
	.string "Tell me something good about\n"
	.string "yourself. What's your profile?$"
#endif

Text_ExplainProfile:
#ifdef VIETNAMESE
	.string "Hồ sơ gồm bốn từ\n"
	.string "hoặc cụm từ.\p"
	.string "Có rất nhiều từ để em chọn\n"
	.string "cho hồ sơ của mình.\p"
	.string "Các từ và cụm từ được xếp\n"
	.string "thành nhiều nhóm tiện lợi.\p"
	.string "Trước tiên hãy chọn một nhóm,\n"
	.string "rồi chọn từ hoặc cụm từ.\p"
	.string "…Dễ hơn em tưởng đấy.\n"
	.string "Sao em không thử xem?$"
#else
	.string "A profile is written using four\n"
	.string "words or phrases.\p"
	.string "There're plenty of words to choose\n"
	.string "from for your profile.\p"
	.string "The words and phrases are placed\n"
	.string "in several convenient groups.\p"
	.string "First, choose a group, then choose\n"
	.string "a word or phrase.\p"
	.string "…It's easier than it sounds.\n"
	.string "Why don't you try it?$"
#endif

Text_WhatsYourProfile:
#ifdef VIETNAMESE
	.string "Hồ sơ của em thế nào?$"
#else
	.string "What's your profile?$"
#endif

Text_DontBeLikeThat:
#ifdef VIETNAMESE
	.string "Ôi… Đừng thế mà.\n"
	.string "Cho chị biết hồ sơ của em đi.$"
#else
	.string "Aww… Don't be like that.\n"
	.string "You can tell me your profile.$"
#endif

Text_DecidedNotTo:
#ifdef VIETNAMESE
	.string "Ơ, em đổi ý rồi à?\n"
	.string "Em hay thay đổi ghê nhỉ?$"
#else
	.string "Oh, you've decided not to?\n"
	.string "You're fickle, aren't you?$"
#endif

Text_HiWeMeetAgain:
#ifdef VIETNAMESE
	.string "Chào em!\n"
	.string "Mình lại gặp nhau rồi!$"
#else
	.string "Hi!\n"
	.string "We meet again!$"
#endif

Text_ChangeYourProfile:
#ifdef VIETNAMESE
	.string "Em có muốn đổi hồ sơ\n"
	.string "của mình không?$"
#else
	.string "Would you like to change your\n"
	.string "profile?$"
#endif

Text_WhatAreYouLikeNow:
#ifdef VIETNAMESE
	.string "Giờ em là người thế nào?\n"
	.string "Chị rất muốn biết đấy.$"
#else
	.string "What are you like now?\n"
	.string "I'd really like to know.$"
#endif

Text_LikeProfileWayItIs:
#ifdef VIETNAMESE
	.string "Được rồi, em thích giữ\n"
	.string "hồ sơ như cũ.\p"
	.string "Chị cũng thấy vậy là hay.$"
#else
	.string "Okay, you like your profile the\n"
	.string "way it is.\p"
	.string "I think so, too.$"
#endif

Text_ProfileSaysSomethingAboutYou:
#ifdef VIETNAMESE
	.string "Ừm ừm…\p"
	.string "Hồ sơ của em nói lên nhiều\n"
	.string "điều về con người em đấy.\p"
	.string "Giờ chị đã hiểu em hơn, nên\n"
	.string "chị em mình càng thân hơn rồi!$"
#else
	.string "Hmhm…\p"
	.string "Your profile really says something\n"
	.string "about who you are.\p"
	.string "Now that I know you better, it \n"
	.string "makes us better friends than ever!$"
#endif

Text_HeardThatBefore:
#ifdef VIETNAMESE
	.string "Ồ, câu này chị từng nghe rồi…\p"
	.string "Hình như em họ chị, sống ở\n"
	.string "rất xa, hồi trước hay nói vậy.$"
#else
	.string "Oh, I've heard that before…\p"
	.string "My cousin, who lives far away,\n"
	.string "always used to say that, I think.$"
#endif

Text_TellMoreNextTime:
#ifdef VIETNAMESE
	.string "Lần sau nhớ kể thêm cho chị\n"
	.string "nghe về em nhé!$"
#else
	.string "Please tell me more about\n"
	.string "yourself next time!$"
#endif
