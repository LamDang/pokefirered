#include "constants/easy_chat.h"
#include "constants/moves.h"

// The Trainer Tower challengers speak in Easy Chat words. Put together word by word,
// they do not make a Vietnamese sentence, so each speech of trainer_tower_sets.c has
// its own translation here, found by its six words. Any other speech (one received
// from an e-Reader card, for example) is still built from the Vietnamese words.
static const u8 sTowerSpeech_000[] = _("Ahaha! Cậu đừng hòng\nđi tiếp được nữa!");
static const u8 sTowerSpeech_001[] = _("Tuyệt vời!\nBái bai nhé!");
static const u8 sTowerSpeech_002[] = _("Á á!!\nTớ bị hạ đo ván hoàn toàn rồi!!");
static const u8 sTowerSpeech_003[] = _("Chậc, chậc…\nCậu mạnh quá đi mất.");
static const u8 sTowerSpeech_004[] = _("Tôi là kẻ trộm đây!\nĐưa cho tôi thứ gì đi!");
static const u8 sTowerSpeech_005[] = _("Cậu chẳng có thứ gì\nmà tôi muốn cả.");
static const u8 sTowerSpeech_006[] = _("Á á!! Tôi xin lỗi!\nTôi xin hàng!");
static const u8 sTowerSpeech_007[] = _("Tôi sẽ bỏ nghề ăn trộm.");
static const u8 sTowerSpeech_008[] = _("Hãy nhìn siêu năng lực\ncủa POKéMON nhà tôi!");
static const u8 sTowerSpeech_009[] = _("Phi thường lắm phải không?\nSức mạnh POKéMON là thế đấy.");
static const u8 sTowerSpeech_010[] = _("Đây là một cơn ác mộng\nkinh khủng…!");
static const u8 sTowerSpeech_011[] = _("Đây chỉ là một giấc mơ,\nkhông hơn không kém.");
static const u8 sTowerSpeech_012[] = _("Tôi không thể thua cậu\nở nơi này được.");
static const u8 sTowerSpeech_013[] = _("Cậu đấu hay lắm!\nMột trận đấu tuyệt vời.");
static const u8 sTowerSpeech_014[] = _("Không thể tin nổi…");
static const u8 sTowerSpeech_015[] = _("Tôi thất vọng thật,\nnhưng cậu đã thắng…");
static const u8 sTowerSpeech_016[] = _("Bắt đầu đây!!\nChuẩn bị nhận thua đi nhé.");
static const u8 sTowerSpeech_017[] = _("Hoàn hảo!\nPhần thắng thuộc về bọn tôi.");
static const u8 sTowerSpeech_018[] = _("Thua ư?!\nChắc là cậu đùa thôi!");
static const u8 sTowerSpeech_019[] = _("Sao tôi lại có thể\nthua trận này được chứ?");
static const u8 sTowerSpeech_020[] = _("Mình đang đắm chìm trong\nhạnh phúc yêu đương ngọt ngào.");
static const u8 sTowerSpeech_021[] = _("Ôi, ôi! Anh ấy\nđúng là tuyệt vời quá!");
static const u8 sTowerSpeech_022[] = _("Á á á!!\nCậu đùa mình đấy à?");
static const u8 sTowerSpeech_023[] = _("Cậu là ai vậy?");
static const u8 sTowerSpeech_024[] = _("Mình đang lâng lâng trong\nniềm vui yêu đương đây!!");
static const u8 sTowerSpeech_025[] = _("Ôi…\nBạn gái mình dễ thương quá.");
static const u8 sTowerSpeech_026[] = _("Oa oa!!\nKhông đùa đấy chứ?");
static const u8 sTowerSpeech_027[] = _("Khoan đã…\nCậu là ai thế?");
static const u8 sTowerSpeech_028[] = _("Bọn mình dùng chiến thuật đó\nnhé, được không?");
static const u8 sTowerSpeech_029[] = _("Hoan hô, bọn mình thắng rồi!\nXin lỗi cậu nhé!");
static const u8 sTowerSpeech_030[] = _("Ôi trời!\nThật là quá thảm hại!");
static const u8 sTowerSpeech_031[] = _("Mình chỉ toàn thua thôi…");
static const u8 sTowerSpeech_032[] = _("Cậu… cậu… cậu đừng có mà\nthắng đấy nhé.");
static const u8 sTowerSpeech_033[] = _("Không đùa đấy chứ?\nBọn mình thắng rồi.");
static const u8 sTowerSpeech_034[] = _("Kém quá…\nBọn mình yếu thật…");
static const u8 sTowerSpeech_035[] = _("Ha ha ha…\nBọn mình đúng là vô dụng…");
static const u8 sTowerSpeech_036[] = _("Đừng làm tao phì cười,\nđồ gà mờ.");
static const u8 sTowerSpeech_037[] = _("Mày đúng là thứ gà mờ\nnhãi nhép!");
static const u8 sTowerSpeech_038[] = _("Thì ra mày đã sẵn sàng\nquẩy tới bến rồi!");
static const u8 sTowerSpeech_039[] = _("Khỉ thật!\nTao chẳng hiểu nổi.");
static const u8 sTowerSpeech_040[] = _("Đến giờ trẻ con\nđi ngủ rồi đấy!");
static const u8 sTowerSpeech_041[] = _("Mày chưa đủ gan đâu.");
static const u8 sTowerSpeech_042[] = _("Sao mày lại đè bẹp tao\nthế này hả?");
static const u8 sTowerSpeech_043[] = _("Tao mệt rã rời rồi.\nTao cần chợp mắt một lát.");
static const u8 sTowerSpeech_044[] = _("Yahoo! Tao tới đây!\nTao sẽ xông vào vây lấy mày.");
static const u8 sTowerSpeech_045[] = _("Tao bất khả chiến bại,\nmày hiểu chưa hả?");
static const u8 sTowerSpeech_046[] = _("Cái gì vừa xảy ra vậy?");
static const u8 sTowerSpeech_047[] = _("Lần sau tao nhất định\nsẽ thắng.");
static const u8 sTowerSpeech_048[] = _("POKéMON của tôi đang\ntràn trề sức mạnh đấy.");
static const u8 sTowerSpeech_049[] = _("Sao thế?\nSức mạnh của cậu đâu rồi?");
static const u8 sTowerSpeech_050[] = _("Tôi mắc lừa đòn giả\ncủa cậu mất rồi.");
static const u8 sTowerSpeech_051[] = _("Ồ, phải công nhận!\nCậu đấu xuất sắc đấy!");
static const u8 sTowerSpeech_052[] = _("Tôi nhất định sẽ thắng!!");
static const u8 sTowerSpeech_053[] = _("Tiếc cho cậu thật,\nnhưng tôi quá áp đảo.");
static const u8 sTowerSpeech_054[] = _("Aaa, tức quá!!");
static const u8 sTowerSpeech_055[] = _("Cậu làm tôi bực mình,\nnhưng cậu mạnh đấy.");
static const u8 sTowerSpeech_056[] = _("Ngươi phải dừng bước\ntại đây!");
static const u8 sTowerSpeech_057[] = _("Ngươi quá yếu, chẳng bao giờ\nthắng nổi ta đâu.");
static const u8 sTowerSpeech_058[] = _("Tại sao ta không thể\nđánh bại ngươi?");
static const u8 sTowerSpeech_059[] = _("Ta phải luyện tập\nthêm nữa mới được.");
static const u8 sTowerSpeech_060[] = _("POKéMON của tớ mạnh\nkhủng khiếp đấy!");
static const u8 sTowerSpeech_061[] = _("POKéMON của tớ quá sức\nvới cậu à?");
static const u8 sTowerSpeech_062[] = _("POKéMON của cậu\nmạnh quá mức luôn!");
static const u8 sTowerSpeech_063[] = _("Việc POKéMON nào khắc\nPOKéMON nào quan trọng lắm.");
static const u8 sTowerSpeech_064[] = _("Tôi muốn được đáp lại\nđiều gì đó!");
static const u8 sTowerSpeech_065[] = _("Tôi tin vào POKéMON\ncủa mình!");
static const u8 sTowerSpeech_066[] = _("Tôi cần được đáp lại\nđiều gì đó…");
static const u8 sTowerSpeech_067[] = _("Tôi mãi mãi tin tưởng\nPOKéMON của mình.");
static const u8 sTowerSpeech_068[] = _("Chất độc ghê gớm lắm,\nđúng không nào?");
static const u8 sTowerSpeech_069[] = _("Thấy chưa?\nChất độc đáng sợ lắm nhỉ?");
static const u8 sTowerSpeech_070[] = _("Hả? Chất độc của bọn tớ\nkhông có tác dụng à?");
static const u8 sTowerSpeech_071[] = _("Trúng độc là một cực hình\nkhủng khiếp, đúng không?");
static const u8 sTowerSpeech_072[] = _("Anh trai mình\ntuyệt vời lắm đấy.");
static const u8 sTowerSpeech_073[] = _("Anh trai mình\ntuyệt vời quá đi mất.");
static const u8 sTowerSpeech_074[] = _("Anh trai mình\nkhông tuyệt vời sao?");
static const u8 sTowerSpeech_075[] = _("Anh ơi, cố lên!");
static const u8 sTowerSpeech_076[] = _("Mình tuyệt vời lắm đấy!");
static const u8 sTowerSpeech_077[] = _("Mình tuyệt vời quá đi mất!");
static const u8 sTowerSpeech_078[] = _("Hả? Mình không\ntuyệt vời lắm sao?");
static const u8 sTowerSpeech_079[] = _("Mình sẽ cố gắng hết sức!");
static const u8 sTowerSpeech_080[] = _("Mình sẽ thật cố gắng\ncho mà xem!");
static const u8 sTowerSpeech_081[] = _("Hi hi, hoan hô!");
static const u8 sTowerSpeech_082[] = _("Oa oa oa!");
static const u8 sTowerSpeech_083[] = _("Mình sẽ cố gắng\nđể giỏi hơn.");
static const u8 sTowerSpeech_084[] = _("Bọn mình cùng cố gắng nào!");
static const u8 sTowerSpeech_085[] = _("Hi hi hi…");
static const u8 sTowerSpeech_086[] = _("Bọn mình phải phối hợp\ntốt hơn mới được.");
static const u8 sTowerSpeech_087[] = _("ĐỘNG ĐẤT của bọn tôi sẽ\nlàm cậu run lẩy bẩy.");
static const u8 sTowerSpeech_088[] = _("Đang run lẩy bẩy hả?");
static const u8 sTowerSpeech_089[] = _("Tôi run lẩy bẩy hết rồi…");
static const u8 sTowerSpeech_090[] = _("Bạn gái tôi không run đâu,\ncô ấy đang say đắm vì yêu.");
static const u8 sTowerSpeech_091[] = _("POKéMON của tôi chẳng\nrun lẩy bẩy chút nào đâu.");
static const u8 sTowerSpeech_092[] = _("Thấy chưa?\nTôi có nói dối đâu!");
static const u8 sTowerSpeech_093[] = _("Hả? Cậu làm tôi\nrun lẩy bẩy mất rồi.");
static const u8 sTowerSpeech_094[] = _("Tôi đang say đắm anh ấy,\nchứ không phải run đâu.");
static const u8 sTowerSpeech_095[] = _("Thế giới xanh rất quan trọng,\nđúng không nào?");
static const u8 sTowerSpeech_096[] = _("Phần thua thuộc về cậu.");
static const u8 sTowerSpeech_097[] = _("Hãy đối xử tử tế\nvới thế giới xanh.");
static const u8 sTowerSpeech_098[] = _("Đừng bao giờ đầu độc\nthế giới xanh nhé.");
static const u8 sTowerSpeech_099[] = _("Tôi bảo vệ thế giới xanh\nvĩ đại này.");
static const u8 sTowerSpeech_100[] = _("Nếm mùi chưa!\nPhần thua là của cậu đấy.");
static const u8 sTowerSpeech_101[] = _("Hãy bảo vệ\nthế giới xanh.");
static const u8 sTowerSpeech_102[] = _("Hãy bảo vệ và hồi sinh\nthế giới xanh.");
static const u8 sTowerSpeech_103[] = _("Cùng đấu một trận thật\nsôi động ở đây nào.");
static const u8 sTowerSpeech_104[] = _("Cậu yếu quá, chẳng làm\ntrận đấu sôi động lên được.");
static const u8 sTowerSpeech_105[] = _("Cậu mạnh thật. Trận vừa rồi\ndữ dội và sôi động quá.");
static const u8 sTowerSpeech_106[] = _("Sau trận đấu sôi động đó,\ntôi mệt lử rồi.");
static const u8 sTowerSpeech_107[] = _("Đấu thôi!\nTớ sẽ không thua đâu!");
static const u8 sTowerSpeech_108[] = _("Tớ đã bảo là\ntớ sẽ thắng mà.");
static const u8 sTowerSpeech_109[] = _("Ơ? ………\nTớ thua rồi à?");
static const u8 sTowerSpeech_110[] = _("Cậu mạnh quá.");
static const u8 sTowerSpeech_111[] = _("Mùi hương ngọt ngào này…\nBạn có thích không?");
static const u8 sTowerSpeech_112[] = _("Dễ chịu lắm phải không?");
static const u8 sTowerSpeech_113[] = _("Như thế không dễ chịu\nhay sao?");
static const u8 sTowerSpeech_114[] = _("Tôi làm mọi thứ tươi mới nhờ\nliệu pháp hương thơm mát lành.");
static const u8 sTowerSpeech_115[] = _("Tiếc quá, đến đây là\nhết đường của cậu rồi.");
static const u8 sTowerSpeech_116[] = _("Xin lỗi nhé…");
static const u8 sTowerSpeech_117[] = _("Thật khó tin…");
static const u8 sTowerSpeech_118[] = _("Cậu có sức mạnh thuần khiết,\nhoàn toàn tự nhiên.");
static const u8 sTowerSpeech_119[] = _("Tôi khá hài lòng với\nđộ rắn rỏi của mình đấy.");
static const u8 sTowerSpeech_120[] = _("Gràooo! Thật hả?\nTôi thắng rồi sao?");
static const u8 sTowerSpeech_121[] = _("Cậu làm tôi sốc đến mức\nhết cả vui rồi.");
static const u8 sTowerSpeech_122[] = _("Làm tốt lắm!\nCậu thật tuyệt vời!");
static const u8 sTowerSpeech_123[] = _("Hôm nay tôi không định\nthua đâu nhé!");
static const u8 sTowerSpeech_124[] = _("Tuyệt!! Hôm nay tôi\nyêu bản thân mình quá!");
static const u8 sTowerSpeech_125[] = _("Hình như lúc nãy đầu óc tôi\nhơi rối thì phải…");
static const u8 sTowerSpeech_126[] = _("Hôm nay cậu mạnh quá,\nchỉ vậy thôi!");
static const u8 sTowerSpeech_127[] = _("Nào, bắt đầu ngay thôi!");
static const u8 sTowerSpeech_128[] = _("Yo!! Giờ nhóc\nchịu thua chưa, hả?");
static const u8 sTowerSpeech_129[] = _("Thế là hết rồi…\nTôi đầu hàng.");
static const u8 sTowerSpeech_130[] = _("Được rồi, tôi chịu…\nTôi thua rồi.");
static const u8 sTowerSpeech_131[] = _("Tớ sẽ cố gắng hết sức!");
static const u8 sTowerSpeech_132[] = _("Giỏi lắm, cậu em trai\ntuyệt vời của chị!");
static const u8 sTowerSpeech_133[] = _("Haizz… Đời là thế mà.");
static const u8 sTowerSpeech_134[] = _("Nào, em trai tuyệt vời\ncủa chị, cố lên, cố lên!");
static const u8 sTowerSpeech_135[] = _("Hì hì hì… Bọn tớ\nkhông bao giờ thua đâu!");
static const u8 sTowerSpeech_136[] = _("Hì hì hì… Bọn tớ mạnh thế này\nthì thua sao được!");
static const u8 sTowerSpeech_137[] = _("Hả, cái gì?\nCậu đùa đấy à?");
static const u8 sTowerSpeech_138[] = _("Oa oa oa…\nChị ơi!");
static const u8 sTowerSpeech_139[] = _("Cậu là đối thủ của bọn tôi à?\nDễ ăn rồi, hahaha!");
static const u8 sTowerSpeech_140[] = _("Hahaha! Xin lỗi bạn hiền,\nthua đau quá nhỉ!");
static const u8 sTowerSpeech_141[] = _("Bạn hiền à,\ncậu nghiêm túc thật đấy nhỉ?");
static const u8 sTowerSpeech_142[] = _("Làm ơn biến đi giùm cái\nđược không?");
static const u8 sTowerSpeech_143[] = _("Cậu là đối thủ của bọn tôi à?\nHi hi…");
static const u8 sTowerSpeech_144[] = _("Hi hi…\nCho tôi xin lỗi nhiều nhé!");
static const u8 sTowerSpeech_145[] = _("Trời ơi,\nthật không thể tin nổi!");
static const u8 sTowerSpeech_146[] = _("Bọn tôi phải luyện tập\nthêm nữa mới được.");
static const u8 sTowerSpeech_147[] = _("Chắc chắn bọn tớ\nsẽ thắng cho mà xem!");
static const u8 sTowerSpeech_148[] = _("Hoan hô, hoan hô!!");
static const u8 sTowerSpeech_149[] = _("Ơ kìa! Oa oa oa!!");
static const u8 sTowerSpeech_150[] = _("Xin lỗi nha, nhưng mà\ncậu mạnh quá đi mất!");
static const u8 sTowerSpeech_151[] = _("Liệu bọn tớ có thắng không?\nHồi hộp quá đi!");
static const u8 sTowerSpeech_152[] = _("Hoan hô, hoan hô!!\nCậu làm tớ vui quá!");
static const u8 sTowerSpeech_153[] = _("Cậu không được\nbắt nạt trẻ con như thế!");
static const u8 sTowerSpeech_154[] = _("Tớ là cô bé POKéMON.\nTớ xông lên đây!");
static const u8 sTowerSpeech_155[] = _("Oa! Tớ thắng rồi hả?");
static const u8 sTowerSpeech_156[] = _("Ôi trời…\nTớ không thắng nổi rồi…");
static const u8 sTowerSpeech_157[] = _("Cậu là HUẤN LUYỆN VIÊN\ntốt bụng. Cảm ơn cậu nhé!");
static const u8 sTowerSpeech_158[] = _("Xin chào!\nTôi là một tiểu thư POKéMON.");
static const u8 sTowerSpeech_159[] = _("Ôi chao ôi…\nTôi xin lỗi nhé.");
static const u8 sTowerSpeech_160[] = _("Bạn giỏi hơn cả\nmột tiểu thư POKéMON.");
static const u8 sTowerSpeech_161[] = _("Hô hô hô! Cảm ơn bạn vì\ntrận đấu thú vị vừa rồi.");
static const u8 sTowerSpeech_162[] = _("Nữ anh hùng POKéMON,\nđó chính là tôi!");
static const u8 sTowerSpeech_163[] = _("Ahaha, không thể nào!\nCậu yếu quá, thật đấy!");
static const u8 sTowerSpeech_164[] = _("Tại sao?!\nCậu đừng có nói dối chứ!");
static const u8 sTowerSpeech_165[] = _("Trận đấu hay lắm!\nCảm ơn đã giúp tôi giải trí.");
static const u8 sTowerSpeech_166[] = _("Cứ thong thả thôi…\nĐiều đó quan trọng lắm.");
static const u8 sTowerSpeech_167[] = _("Bỏ cuộc là thua đấy,\nnhóc ạ!");
static const u8 sTowerSpeech_168[] = _("Ối, nhóc thắng dễ quá nhỉ.");
static const u8 sTowerSpeech_169[] = _("Tôi không oán hận gì\nnhóc đâu, nhưng mà…");
static const u8 sTowerSpeech_170[] = _("Thời trang đi câu của tôi\ncó sức hút tuyệt vời!");
static const u8 sTowerSpeech_171[] = _("Sức hút thời trang tuyệt vời\ncủa tôi đã chiến thắng!");
static const u8 sTowerSpeech_172[] = _("Ối chà…\nRa là tôi thua rồi.");
static const u8 sTowerSpeech_173[] = _("Sức hút thời trang đâu có\ngiúp tôi thắng trận.");
static const u8 sTowerSpeech_174[] = _("Hửm? Cháu có giỏi không?");
static const u8 sTowerSpeech_175[] = _("Ra vậy, ta đã nhầm rồi…");
static const u8 sTowerSpeech_176[] = _("Cháu quả đúng là\nHUẤN LUYỆN VIÊN bậc thầy!");
static const u8 sTowerSpeech_177[] = _("Xin lỗi vì đối thủ của cháu\nlại chỉ là một kẻ như ta.");
static const u8 sTowerSpeech_178[] = _("Nào, cùng mở tiệc\nNỔ tưng bừng thôi!");
static const u8 sTowerSpeech_179[] = _("Chúc mừng nhóc đã thua nhé,\nvua tiệc tùng nhí!");
static const u8 sTowerSpeech_180[] = _("TỰ NỔ đẹp lắm!\nNhóc thật hoàn hảo!");
static const u8 sTowerSpeech_181[] = _("Nhóc muốn quẩy thêm\nchút nữa không?");
static const u8 sTowerSpeech_182[] = _("SÓNG ĐIỆN đây!\nĐừng có CUỐN tôi nhé!");
static const u8 sTowerSpeech_183[] = _("Hãy nhận món quà\nSÓNG ĐIỆN của tôi!");
static const u8 sTowerSpeech_184[] = _("CUỐN, TRÓI, LỐC GIÓ điện\nxoáy tít vòng quanh…");
static const u8 sTowerSpeech_185[] = _("LỐC GIÓ xoáy tít…\nXoáy tít LỐC GIÓ…");
static const u8 sTowerSpeech_186[] = _("Giờ đây sức mạnh này\nđã hoàn thiện!");
static const u8 sTowerSpeech_187[] = _("Không MẮT TINH nào cản nổi\nsức mạnh của ta!");
static const u8 sTowerSpeech_188[] = _("Xem đây! BẺ CONG THÌA!\n…Cái gì?");
static const u8 sTowerSpeech_189[] = _("ĐẠI SẢNH DANH VỌNG giới\nBẺ CONG THÌA sẽ có tên ta!");
static const u8 sTowerSpeech_190[] = _("Xem đây! Chiến lược anh hùng\nlãng mạn kỹ thuật số của tôi!");
static const u8 sTowerSpeech_191[] = _("Đó là sức mạnh của chế độ\nsiêu cấp kỹ thuật số!");
static const u8 sTowerSpeech_192[] = _("Chiến lược hoàn hảo của tôi\nbị đánh tơi tả rồi sao?");
static const u8 sTowerSpeech_193[] = _("Chiến lược bất bại của tôi\nđã bị phá tan…");
static const u8 sTowerSpeech_194[] = _("Hệ thống thời trang toàn diện\ntối thượng, khởi động!");
static const u8 sTowerSpeech_195[] = _("Chính là nó! Sức mạnh\ntừ hệ thống của bọn tôi!");
static const u8 sTowerSpeech_196[] = _("Được rồi! Hệ thống CHẠY TRỐN\nbằng TIA SÉT, khởi động!");
static const u8 sTowerSpeech_197[] = _("Mời cậu đi tiếp cho! Xì…");
static const u8 sTowerSpeech_198[] = _("Trời sắp lạnh kinh khủng\nrồi đấy!");
static const u8 sTowerSpeech_199[] = _("Thế là xong!\nTrời ơi, tớ lạnh quá!");
static const u8 sTowerSpeech_200[] = _("Lạnh buốt thế này\nthì tớ thắng sao nổi…");
static const u8 sTowerSpeech_201[] = _("Cái lạnh buốt này\nlàm tớ run cầm cập…");
static const u8 sTowerSpeech_202[] = _("Chị em tớ bơi nhanh quá,\ngiờ tớ thấy lạnh ghê.");
static const u8 sTowerSpeech_203[] = _("Tớ thắng rồi mà người\nvẫn chẳng ấm lên tí nào.");
static const u8 sTowerSpeech_204[] = _("Tớ thèm món gì đó\nnong nóng quá đi!");
static const u8 sTowerSpeech_205[] = _("Chị ơi, cho em cái gì\nnong nóng đi mà!");
static const u8 sTowerSpeech_206[] = _("Chào mừng đến với SÓNG ĐIỆN\nBÃO CÁT tình yêu của bọn tôi!");
static const u8 sTowerSpeech_207[] = _("La la la! Đời bọn tôi\nngập tràn tình yêu, la la la!");
static const u8 sTowerSpeech_208[] = _("Tôi phải xả hết\ncơn bực tức này mới được!");
static const u8 sTowerSpeech_209[] = _("Nhóc chỉ là một đứa trẻ con\nthôi mà, ahaha!");
static const u8 sTowerSpeech_210[] = _("Anh cực dương, em cực âm,\nLỰC NAM CHÂM tình yêu!");
static const u8 sTowerSpeech_211[] = _("Đừng hòng cản đoàn tàu\ntình yêu của bọn tôi!");
static const u8 sTowerSpeech_212[] = _("Đến tiếng kêu của nó\ncũng đáng yêu ghê!");
static const u8 sTowerSpeech_213[] = _("Nhóc có thời gian\nđứng nói chuyện à?");
static const u8 sTowerSpeech_214[] = _("La la la! Cùng hát vang\nvề sức mạnh của điện nào!");
static const u8 sTowerSpeech_215[] = _("Tĩnh điện chính là điện,\nđúng thế đấy!");
static const u8 sTowerSpeech_216[] = _("Điện! Tôi phát cuồng vì\ntivi kỹ thuật số của mình!");
static const u8 sTowerSpeech_217[] = _("Điện! Đó là sức mạnh\ncủa thiên nhiên!");
static const u8 sTowerSpeech_218[] = _("TIA SÉT cũng là điện đấy!");
static const u8 sTowerSpeech_219[] = _("Điện! Nhờ nó mà có\nkết nối không dây!");
static const u8 sTowerSpeech_220[] = _("Điện! Đúng là một báu vật!");
static const u8 sTowerSpeech_221[] = _("ĐIỆN GIẬT là điện đấy,\nbiết không hả?");
static const u8 sTowerSpeech_222[] = _("Điện! Lóe sáng, lóe sáng,\nlóe sáng!!");
static const u8 sTowerSpeech_223[] = _("Tất cả cùng nhau nào!\nTia lửa điện, tia lửa điện!");
static const u8 sTowerSpeech_224[] = _("Tôi là trưởng nhóm đây!");
static const u8 sTowerSpeech_225[] = _("Mà tôi là\ntrưởng nhóm gì ấy nhỉ?");
static const u8 sTowerSpeech_226[] = _("Tôi đâu phải trưởng nhóm,\nnói dối tí thôi mà!");
static const u8 sTowerSpeech_227[] = _("Này! Dưới đất\nnhớp nháp quá đi!");
static const u8 sTowerSpeech_228[] = _("Thật đấy, HUẤN LUYỆN VIÊN\nsố 1 ở đây chính là tớ!");
static const u8 sTowerSpeech_229[] = _("Tớ có nói là số 1\nvề cái gì đâu nào!");
static const u8 sTowerSpeech_230[] = _("Lần sau tớ sẽ mạnh áp đảo\ncho mà xem!");
static const u8 sTowerSpeech_231[] = _("Cậu gạt phăng tớ đi cứ như\ntớ chẳng là gì vậy!");
static const u8 sTowerSpeech_232[] = _("Tôi là số 1 thế giới\nvề khoản UỐNG SỮA!");
static const u8 sTowerSpeech_233[] = _("Tôi đã thắng trận đấu\nUỐNG SỮA này!");
static const u8 sTowerSpeech_234[] = _("Tôi không uống thêm\nđược nữa đâu…");
static const u8 sTowerSpeech_235[] = _("Ối! Nước dãi của tôi\nchảy tùm lum rồi!");

static const struct TrainerTowerSpeech
{
    u16 words[6];
    const u8 *text;
} sTrainerTowerSpeeches[] = {
    {{EC_WORD_AHAHA, EC_WORD_YOU_RE, EC_WORD_NOT, EC_WORD_GOING, EC_WORD_ANYWHERE, EC_WORD_EXCL}, sTowerSpeech_000},
    {{EC_WORD_ALL_RIGHT, EC_WORD_EXCL, EC_WORD_BYE_BYE, EC_WORD_EXCL, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED}, sTowerSpeech_001},
    {{EC_WORD_HIYAH, EC_WORD_EXCL_EXCL, EC_WORD_DONE, EC_WORD_IN, EC_WORD_TOTALLY, EC_WORD_EXCL_EXCL}, sTowerSpeech_002},
    {{EC_WORD_TCH, EC_WORD_TCH, EC_WORD_YOU_RE, EC_WORD_TOO_STRONG, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED}, sTowerSpeech_003},
    {{EC_WORD_I_AM, EC_WORD_A, EC_MOVE2(THIEF), EC_WORD_EXCL, EC_WORD_GIVE_ME, EC_WORD_SOMETHING}, sTowerSpeech_004},
    {{EC_WORD_YOU_VE, EC_WORD_GOT, EC_WORD_NOTHING, EC_WORD_THAT, EC_WORD_I, EC_WORD_WANT}, sTowerSpeech_005},
    {{EC_WORD_EEK, EC_WORD_EXCL_EXCL, EC_WORD_I_AM, EC_WORD_SORRY, EC_WORD_I, EC_WORD_SURRENDER}, sTowerSpeech_006},
    {{EC_WORD_I, EC_WORD_WILL, EC_WORD_STOP, EC_WORD_BEING, EC_WORD_A, EC_MOVE2(THIEF)}, sTowerSpeech_007},
    {{EC_WORD_LOOK, EC_WORD_AT, EC_WORD_MY, EC_WORD_POKEMON, EC_MOVE2(SUPERPOWER), EC_WORD_EXCL}, sTowerSpeech_008},
    {{EC_WORD_ISN_T, EC_WORD_IT, EC_WORD_INCREDIBLE, EC_WORD_QUES, EC_WORD_POKEMON, EC_WORD_POWER}, sTowerSpeech_009},
    {{EC_WORD_THIS, EC_WORD_IS, EC_WORD_AN, EC_WORD_AWFUL, EC_MOVE(NIGHTMARE), EC_WORD_ELLIPSIS_EXCL}, sTowerSpeech_010},
    {{EC_WORD_THIS, EC_WORD_IS, EC_WORD_A, EC_WORD_DREAM, EC_WORD_NOTHING, EC_WORD_MORE}, sTowerSpeech_011},
    {{EC_WORD_I, EC_WORD_CAN_T, EC_WORD_LOSE, EC_WORD_TO, EC_WORD_YOU, EC_WORD_HERE}, sTowerSpeech_012},
    {{EC_WORD_VERY, EC_WORD_WELL, EC_WORD_DONE, EC_WORD_EXCL, EC_WORD_GOOD, EC_WORD_BATTLE}, sTowerSpeech_013},
    {{EC_WORD_UNBELIEVABLE, EC_WORD_ELLIPSIS, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED}, sTowerSpeech_014},
    {{EC_WORD_I_AM, EC_WORD_DISAPPOINTED, EC_WORD_BUT, EC_WORD_YOU, EC_WORD_WIN, EC_WORD_ELLIPSIS}, sTowerSpeech_015},
    {{EC_WORD_HERE_GOES, EC_WORD_EXCL_EXCL, EC_WORD_GET, EC_WORD_READY, EC_WORD_TO, EC_WORD_LOSE}, sTowerSpeech_016},
    {{EC_WORD_PERFECT, EC_WORD_EXCL, EC_WORD_WE, EC_WORD_GET, EC_WORD_THE, EC_WORD_WIN}, sTowerSpeech_017},
    {{EC_WORD_LOST, EC_WORD_QUES_EXCL, EC_WORD_YOU, EC_WORD_MUST_BE, EC_WORD_JOKING, EC_WORD_EXCL}, sTowerSpeech_018},
    {{EC_WORD_HOW, EC_WORD_COULD, EC_WORD_I, EC_WORD_LOSE, EC_WORD_THIS, EC_WORD_QUES}, sTowerSpeech_019},
    {{EC_WORD_I_AM, EC_WORD_SO, EC_WORD_LOST, EC_WORD_IN, EC_WORD_LOVEY_DOVEY, EC_WORD_HAPPINESS}, sTowerSpeech_020},
    {{EC_WORD_OH, EC_WORD_OH, EC_WORD_HE, EC_WORD_IS, EC_WORD_REALLY, EC_WORD_AWESOME}, sTowerSpeech_021},
    {{EC_WORD_AIYEEH, EC_WORD_EXCL_EXCL, EC_WORD_YOU_RE, EC_WORD_NOT, EC_WORD_SERIOUS, EC_WORD_QUES}, sTowerSpeech_022},
    {{EC_WORD_WHO, EC_WORD_ARE, EC_WORD_YOU, EC_WORD_QUES, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED}, sTowerSpeech_023},
    {{EC_WORD_I_AM, EC_WORD_GIDDY, EC_WORD_WITH, EC_WORD_LOVEY_DOVEY, EC_WORD_JOY, EC_WORD_EXCL_EXCL}, sTowerSpeech_024},
    {{EC_WORD_SIGH, EC_WORD_ELLIPSIS, EC_WORD_MY, EC_WORD_GIRL, EC_WORD_IS, EC_WORD_CUTE}, sTowerSpeech_025},
    {{EC_WORD_WAAAH, EC_WORD_EXCL_EXCL, EC_WORD_YOU, EC_WORD_CAN_T, EC_WORD_BE, EC_WORD_SERIOUS}, sTowerSpeech_026},
    {{EC_WORD_WAIT, EC_WORD_ELLIPSIS, EC_WORD_WHO, EC_WORD_ARE, EC_WORD_YOU, EC_WORD_QUES}, sTowerSpeech_027},
    {{EC_WORD_WE_RE, EC_WORD_USING, EC_WORD_THAT, EC_WORD_STRATEGY, EC_WORD_OKAY, EC_WORD_QUES}, sTowerSpeech_028},
    {{EC_WORD_YAY, EC_WORD_WE, EC_WORD_WON, EC_WORD_EXCL, EC_WORD_SORRY, EC_WORD_EXCL}, sTowerSpeech_029},
    {{EC_WORD_AWW, EC_WORD_EXCL, EC_WORD_THAT_WAS, EC_WORD_REALLY, EC_WORD_TERRIBLE, EC_WORD_EXCL}, sTowerSpeech_030},
    {{EC_WORD_ALL, EC_WORD_I, EC_WORD_DO, EC_WORD_IS, EC_WORD_LOSE, EC_WORD_ELLIPSIS}, sTowerSpeech_031},
    {{EC_WORD_YOU, EC_WORD_YOU, EC_WORD_YOU, EC_WORD_BETTER, EC_WORD_NOT, EC_WORD_WIN}, sTowerSpeech_032},
    {{EC_WORD_YOU_RE, EC_WORD_NOT, EC_WORD_JOKING, EC_WORD_QUES, EC_WORD_WE, EC_WORD_WON}, sTowerSpeech_033},
    {{EC_WORD_WIMPY, EC_WORD_ELLIPSIS, EC_WORD_WE, EC_WORD_WERE, EC_WORD_WEAK, EC_WORD_ELLIPSIS}, sTowerSpeech_034},
    {{EC_WORD_HAHAHA, EC_WORD_ELLIPSIS, EC_WORD_WE_RE, EC_WORD_TOTALLY, EC_WORD_USELESS, EC_WORD_ELLIPSIS}, sTowerSpeech_035},
    {{EC_WORD_DON_T, EC_WORD_MAKE, EC_WORD_ME, EC_WORD_GIGGLE, EC_WORD_YOU, EC_WORD_PUSHOVER}, sTowerSpeech_036},
    {{EC_WORD_WHAT, EC_WORD_A_LITTLE, EC_WORD_PUSHOVER, EC_WORD_YOU, EC_WORD_ARE, EC_WORD_EXCL}, sTowerSpeech_037},
    {{EC_WORD_YOU, EC_WORD_WERE, EC_WORD_READY, EC_WORD_TO, EC_WORD_ROCK, EC_WORD_EXCL}, sTowerSpeech_038},
    {{EC_WORD_DARN, EC_WORD_EXCL, EC_WORD_I, EC_WORD_DON_T, EC_WORD_GET, EC_WORD_IT}, sTowerSpeech_039},
    {{EC_WORD_IT_S, EC_WORD_SLEEP, EC_WORD_TIME, EC_WORD_FOR, EC_WORD_CHILDREN, EC_WORD_EXCL}, sTowerSpeech_040},
    {{EC_WORD_NOT, EC_WORD_GUTSY, EC_WORD_ENOUGH, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED}, sTowerSpeech_041},
    {{EC_WORD_WHY, EC_WORD_DID, EC_WORD_YOU, EC_WORD_CRUSH, EC_WORD_ME, EC_WORD_QUES}, sTowerSpeech_042},
    {{EC_WORD_I_AM, EC_WORD_BEAT, EC_WORD_I, EC_WORD_NEED, EC_WORD_A, EC_WORD_NAP}, sTowerSpeech_043},
    {{EC_WORD_YAHOO, EC_WORD_EXCL, EC_WORD_HERE_I_COME, EC_WORD_TO, EC_WORD_SWARM, EC_WORD_YOU}, sTowerSpeech_044},
    {{EC_WORD_I_AM, EC_WORD_INVINCIBLE, EC_WORD_YOU, EC_WORD_GOT, EC_WORD_THAT, EC_WORD_QUES}, sTowerSpeech_045},
    {{EC_WORD_WHAT, EC_WORD_WAS, EC_WORD_THAT, EC_WORD_QUES, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED}, sTowerSpeech_046},
    {{EC_WORD_I_AM, EC_WORD_GOING, EC_WORD_TO, EC_WORD_WIN, EC_WORD_NEXT, EC_WORD_TIME}, sTowerSpeech_047},
    {{EC_WORD_MY, EC_WORD_POKEMON, EC_WORD_ARE, EC_WORD_FULL, EC_WORD_OF, EC_WORD_POWER}, sTowerSpeech_048},
    {{EC_WORD_WHAT_S_UP_QUES, EC_WORD_WHERE, EC_WORD_IS, EC_WORD_YOUR, EC_WORD_POWER, EC_WORD_QUES}, sTowerSpeech_049},
    {{EC_WORD_YOU, EC_WORD_GOT, EC_WORD_ME, EC_WORD_WITH, EC_WORD_YOUR, EC_MOVE2(FAKE_OUT)}, sTowerSpeech_050},
    {{EC_WORD_OH_YEAH, EC_WORD_EXCL, EC_WORD_THAT_S, EC_WORD_PRETTY, EC_WORD_EXCELLENT, EC_WORD_EXCL}, sTowerSpeech_051},
    {{EC_WORD_I, EC_WORD_WILL, EC_WORD_WIN, EC_WORD_EXCL_EXCL, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED}, sTowerSpeech_052},
    {{EC_WORD_IT_S, EC_WORD_TOO, EC_WORD_BAD, EC_WORD_BUT, EC_WORD_I_AM, EC_WORD_OVERWHELMING}, sTowerSpeech_053},
    {{EC_WORD_ARRGH, EC_WORD_EXCL_EXCL, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED}, sTowerSpeech_054},
    {{EC_WORD_YOU, EC_WORD_ANGER, EC_WORD_ME, EC_WORD_BUT, EC_WORD_YOU_RE, EC_WORD_TOUGH}, sTowerSpeech_055},
    {{EC_WORD_THIS, EC_WORD_IS, EC_WORD_WHERE, EC_WORD_YOU, EC_WORD_STOP, EC_WORD_EXCL}, sTowerSpeech_056},
    {{EC_WORD_YOU_RE, EC_WORD_TOO_WEAK, EC_WORD_TO, EC_WORD_EVER, EC_WORD_BEAT, EC_WORD_ME}, sTowerSpeech_057},
    {{EC_WORD_WHY, EC_WORD_COULDN_T, EC_WORD_I, EC_WORD_BEAT, EC_WORD_YOU, EC_WORD_QUES}, sTowerSpeech_058},
    {{EC_WORD_I, EC_WORD_HAVE, EC_WORD_TO, EC_WORD_TRAIN, EC_WORD_SOME, EC_WORD_MORE}, sTowerSpeech_059},
    {{EC_WORD_MY, EC_WORD_POKEMON, EC_WORD_ARE, EC_WORD_SCARY, EC_WORD_STRONG, EC_WORD_EXCL}, sTowerSpeech_060},
    {{EC_WORD_WERE, EC_WORD_MY, EC_WORD_POKEMON, EC_WORD_TOO, EC_WORD_MUCH, EC_WORD_QUES}, sTowerSpeech_061},
    {{EC_WORD_YOUR, EC_WORD_POKEMON, EC_WORD_ARE, EC_WORD_WAY, EC_WORD_TOO_STRONG, EC_WORD_EXCL}, sTowerSpeech_062},
    {{EC_WORD_THE, EC_WORD_WAY, EC_WORD_POKEMON, EC_WORD_MATCH_UP, EC_WORD_IS, EC_WORD_IMPORTANT}, sTowerSpeech_063},
    {{EC_WORD_I, EC_WORD_WANT, EC_WORD_SOMETHING, EC_WORD_IN, EC_MOVE(RETURN), EC_WORD_EXCL}, sTowerSpeech_064},
    {{EC_WORD_I, EC_WORD_BELIEVE, EC_WORD_IN, EC_WORD_MY, EC_WORD_POKEMON, EC_WORD_EXCL}, sTowerSpeech_065},
    {{EC_WORD_I, EC_WORD_NEED, EC_WORD_SOMETHING, EC_WORD_IN, EC_MOVE(RETURN), EC_WORD_ELLIPSIS}, sTowerSpeech_066},
    {{EC_WORD_MY, EC_WORD_POKEMON, EC_WORD_HAVE, EC_WORD_MY, EC_WORD_TRUST, EC_WORD_FOREVER}, sTowerSpeech_067},
    {{EC_WORD_POISON, EC_WORD_IS, EC_WORD_JUST, EC_WORD_SO, EC_WORD_AWFUL, EC_WORD_ISN_T_IT_QUES}, sTowerSpeech_068},
    {{EC_WORD_SEE, EC_WORD_QUES, EC_WORD_ISN_T, EC_WORD_POISON, EC_WORD_TERRIBLE, EC_WORD_QUES}, sTowerSpeech_069},
    {{EC_WORD_HUH_QUES, EC_WORD_OUR, EC_WORD_POISON, EC_WORD_DIDN_T, EC_WORD_WORK, EC_WORD_QUES}, sTowerSpeech_070},
    {{EC_WORD_POISON, EC_WORD_IS, EC_WORD_A, EC_WORD_TERRIBLE, EC_MOVE(TORMENT), EC_WORD_ISN_T_IT_QUES}, sTowerSpeech_071},
    {{EC_WORD_MY, EC_WORD_BIG, EC_WORD_BROTHER, EC_WORD_IS, EC_WORD_REALLY, EC_WORD_AWESOME}, sTowerSpeech_072},
    {{EC_WORD_MY, EC_WORD_BIG, EC_WORD_BROTHER, EC_WORD_IS, EC_WORD_TOO, EC_WORD_AWESOME}, sTowerSpeech_073},
    {{EC_WORD_MY, EC_WORD_BIG, EC_WORD_BROTHER, EC_WORD_ISN_T, EC_WORD_AWESOME, EC_WORD_QUES}, sTowerSpeech_074},
    {{EC_WORD_BIG, EC_WORD_BROTHER, EC_WORD_FIGHT, EC_WORD_EXCL, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED}, sTowerSpeech_075},
    {{EC_WORD_I_AM, EC_WORD_REALLY, EC_WORD_AWESOME, EC_WORD_EXCL, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED}, sTowerSpeech_076},
    {{EC_WORD_I_AM, EC_WORD_TOO, EC_WORD_AWESOME, EC_WORD_EXCL, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED}, sTowerSpeech_077},
    {{EC_WORD_HUH_QUES, EC_WORD_UNDEFINED, EC_WORD_I_AM, EC_WORD_NOT_VERY, EC_WORD_AWESOME, EC_WORD_QUES}, sTowerSpeech_078},
    {{EC_WORD_I, EC_WORD_WILL, EC_WORD_DO, EC_WORD_MY, EC_WORD_BEST, EC_WORD_EXCL}, sTowerSpeech_079},
    {{EC_WORD_I_AM, EC_WORD_GOING, EC_WORD_TO, EC_WORD_TRY, EC_WORD_HARD, EC_WORD_EXCL}, sTowerSpeech_080},
    {{EC_WORD_EHEHE, EC_WORD_YAY, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED}, sTowerSpeech_081},
    {{EC_WORD_WAAAH, EC_WORD_EXCL, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED}, sTowerSpeech_082},
    {{EC_WORD_I, EC_WORD_WILL, EC_WORD_TRY, EC_WORD_TO, EC_WORD_GET, EC_WORD_BETTER}, sTowerSpeech_083},
    {{EC_WORD_LET_S, EC_WORD_TRY, EC_WORD_HARD, EC_WORD_EXCL, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED}, sTowerSpeech_084},
    {{EC_WORD_GIGGLE, EC_WORD_ELLIPSIS, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED}, sTowerSpeech_085},
    {{EC_WORD_WE, EC_WORD_HAVE, EC_WORD_TO, EC_WORD_WORK, EC_WORD_BETTER, EC_WORD_UNDEFINED}, sTowerSpeech_086},
    {{EC_WORD_OUR, EC_MOVE(EARTHQUAKE), EC_WORD_WILL, EC_WORD_MAKE, EC_WORD_YOU, EC_WORD_SHAKY}, sTowerSpeech_087},
    {{EC_WORD_FEELING, EC_WORD_SHAKY, EC_WORD_HUH_QUES, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED}, sTowerSpeech_088},
    {{EC_WORD_I_AM, EC_WORD_ALL, EC_WORD_SHAKY, EC_WORD_ELLIPSIS, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED}, sTowerSpeech_089},
    {{EC_WORD_MY, EC_WORD_GIRL, EC_WORD_ISN_T, EC_WORD_SHAKY, EC_WORD_SHE_IS, EC_WORD_LOVEY_DOVEY}, sTowerSpeech_090},
    {{EC_WORD_MY, EC_WORD_POKEMON, EC_WORD_DOESN_T, EC_WORD_GET, EC_WORD_ALL, EC_WORD_SHAKY}, sTowerSpeech_091},
    {{EC_WORD_SEE, EC_WORD_QUES, EC_WORD_I, EC_WORD_DIDN_T, EC_WORD_LIE, EC_WORD_EXCL}, sTowerSpeech_092},
    {{EC_WORD_HUH_QUES, EC_WORD_YOU, EC_WORD_LEFT, EC_WORD_ME, EC_WORD_FEELING, EC_WORD_SHAKY}, sTowerSpeech_093},
    {{EC_WORD_I_AM, EC_WORD_LOVEY_DOVEY, EC_WORD_FOR, EC_WORD_HIM, EC_WORD_NOT, EC_WORD_SHAKY}, sTowerSpeech_094},
    {{EC_WORD_THE, EC_WORD_GREEN, EC_WORD_WORLD, EC_WORD_IS, EC_WORD_IMPORTANT, EC_WORD_ISN_T_IT_QUES}, sTowerSpeech_095},
    {{EC_WORD_YOU, EC_WORD_TAKE, EC_WORD_THE, EC_WORD_LOSS, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED}, sTowerSpeech_096},
    {{EC_WORD_BE, EC_WORD_KIND, EC_WORD_TO, EC_WORD_THE, EC_WORD_GREEN, EC_WORD_WORLD}, sTowerSpeech_097},
    {{EC_WORD_DON_T, EC_WORD_EVER, EC_WORD_POISON, EC_WORD_THE, EC_WORD_GREEN, EC_WORD_WORLD}, sTowerSpeech_098},
    {{EC_WORD_I, EC_MOVE2(PROTECT), EC_WORD_THE, EC_WORD_GREAT, EC_WORD_GREEN, EC_WORD_WORLD}, sTowerSpeech_099},
    {{EC_WORD_TAKE_THAT, EC_WORD_EXCL, EC_WORD_THE, EC_WORD_LOSS, EC_WORD_IS, EC_WORD_YOURS}, sTowerSpeech_100},
    {{EC_MOVE2(PROTECT), EC_WORD_THE, EC_WORD_GREEN, EC_WORD_WORLD, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED}, sTowerSpeech_101},
    {{EC_MOVE2(PROTECT), EC_WORD_AND, EC_WORD_RESUSCITATE, EC_WORD_THE, EC_WORD_GREEN, EC_WORD_WORLD}, sTowerSpeech_102},
    {{EC_WORD_LET_S, EC_WORD_HAVE, EC_WORD_AN, EC_WORD_EXCITING, EC_WORD_TIME, EC_WORD_HERE}, sTowerSpeech_103},
    {{EC_WORD_YOU_RE, EC_WORD_TOO_WEAK, EC_WORD_TO, EC_WORD_MAKE, EC_WORD_THINGS, EC_WORD_EXCITING}, sTowerSpeech_104},
    {{EC_WORD_YOU_RE, EC_WORD_STRONG, EC_WORD_THAT_WAS, EC_WORD_WILD, EC_WORD_AND, EC_WORD_EXCITING}, sTowerSpeech_105},
    {{EC_WORD_I_AM, EC_WORD_TIRED, EC_WORD_AFTER, EC_WORD_THAT, EC_WORD_EXCITING, EC_WORD_MATCH}, sTowerSpeech_106},
    {{EC_WORD_LET_S, EC_WORD_BATTLE, EC_WORD_I, EC_WORD_WON_T, EC_WORD_LOSE, EC_WORD_EXCL}, sTowerSpeech_107},
    {{EC_WORD_I, EC_WORD_SAID, EC_WORD_THAT, EC_WORD_I, EC_WORD_WOULD, EC_WORD_WIN}, sTowerSpeech_108},
    {{EC_WORD_OH_QUES, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_DID, EC_WORD_I, EC_WORD_LOSE, EC_WORD_QUES}, sTowerSpeech_109},
    {{EC_WORD_YOU_RE, EC_WORD_TOO_STRONG, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED}, sTowerSpeech_110},
    {{EC_WORD_THIS, EC_MOVE(SWEET_SCENT), EC_WORD_YOU, EC_WORD_LIKE, EC_WORD_IT, EC_WORD_QUES}, sTowerSpeech_111},
    {{EC_WORD_WASN_T, EC_WORD_THAT, EC_WORD_NICE, EC_WORD_QUES, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED}, sTowerSpeech_112},
    {{EC_WORD_THAT, EC_WORD_WASN_T, EC_WORD_GOOD, EC_WORD_QUES, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED}, sTowerSpeech_113},
    {{EC_WORD_I, EC_MOVE2(REFRESH), EC_WORD_THINGS, EC_WORD_WITH, EC_WORD_REFRESHING, EC_MOVE(AROMATHERAPY)}, sTowerSpeech_114},
    {{EC_WORD_TOO, EC_WORD_BAD, EC_WORD_IT_S, EC_WORD_OVER, EC_WORD_FOR, EC_WORD_YOU}, sTowerSpeech_115},
    {{EC_WORD_SORRY, EC_WORD_ELLIPSIS, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED}, sTowerSpeech_116},
    {{EC_WORD_THIS, EC_WORD_IS, EC_WORD_HARD, EC_WORD_TO, EC_WORD_BELIEVE, EC_WORD_ELLIPSIS}, sTowerSpeech_117},
    {{EC_WORD_YOU, EC_WORD_HAVE, EC_WORD_PURE_POWER, EC_WORD_THAT, EC_WORD_IS, EC_WORD_NATURAL}, sTowerSpeech_118},
    {{EC_WORD_I_AM, EC_WORD_PRETTY, EC_WORD_HAPPY, EC_WORD_WITH, EC_WORD_MY, EC_WORD_TOUGHNESS}, sTowerSpeech_119},
    {{EC_WORD_WROOOAAR_EXCL, EC_WORD_UNDEFINED, EC_WORD_SERIOUSLY, EC_WORD_I, EC_WORD_WON, EC_WORD_QUES}, sTowerSpeech_120},
    {{EC_WORD_YOU, EC_WORD_SHOCKED, EC_WORD_ME, EC_WORD_OUT, EC_WORD_OF, EC_WORD_HAPPINESS}, sTowerSpeech_121},
    {{EC_WORD_NICE, EC_WORD_WORK, EC_WORD_YOU, EC_WORD_EXCL, EC_WORD_YOU_RE, EC_WORD_FABULOUS}, sTowerSpeech_122},
    {{EC_WORD_I_AM, EC_WORD_NOT, EC_WORD_ABOUT, EC_WORD_TO, EC_WORD_LOSE, EC_WORD_TODAY}, sTowerSpeech_123},
    {{EC_WORD_YES, EC_WORD_EXCL_EXCL, EC_WORD_I, EC_WORD_ADORE, EC_WORD_MYSELF, EC_WORD_TODAY}, sTowerSpeech_124},
    {{EC_WORD_I_WAS, EC_WORD_CONFUSED, EC_WORD_ABOUT, EC_WORD_THINGS, EC_WORD_I, EC_WORD_THINK}, sTowerSpeech_125},
    {{EC_WORD_YOU_RE, EC_WORD_TOO, EC_WORD_STRONG, EC_WORD_TODAY, EC_WORD_THAT_S, EC_WORD_ALL}, sTowerSpeech_126},
    {{EC_WORD_LET_S, EC_WORD_GET, EC_WORD_WITH, EC_WORD_IT, EC_WORD_RIGHT, EC_WORD_AWAY}, sTowerSpeech_127},
    {{EC_WORD_YO, EC_WORD_EXCL_EXCL, EC_WORD_YOU, EC_WORD_GIVE_UP, EC_WORD_NOW, EC_WORD_EH_QUES}, sTowerSpeech_128},
    {{EC_WORD_IT_S, EC_WORD_ALL, EC_WORD_OVER, EC_WORD_ELLIPSIS, EC_WORD_I, EC_WORD_SURRENDER}, sTowerSpeech_129},
    {{EC_WORD_OKAY, EC_WORD_I, EC_WORD_CONCEDE, EC_WORD_ELLIPSIS, EC_WORD_I, EC_WORD_LOST}, sTowerSpeech_130},
    {{EC_WORD_I_AM, EC_WORD_GOING, EC_WORD_TO, EC_WORD_TRY, EC_WORD_MY, EC_WORD_BEST}, sTowerSpeech_131},
    {{EC_WORD_WAY, EC_WORD_TO, EC_WORD_GO, EC_WORD_MY, EC_WORD_AWESOME, EC_WORD_BROTHER}, sTowerSpeech_132},
    {{EC_WORD_SIGH, EC_WORD_ELLIPSIS, EC_WORD_THAT_S, EC_WORD_HOW, EC_WORD_IT, EC_WORD_GOES}, sTowerSpeech_133},
    {{EC_WORD_OKAY, EC_WORD_MY, EC_WORD_AWESOME, EC_WORD_BROTHER, EC_WORD_FIGHT, EC_WORD_FIGHT}, sTowerSpeech_134},
    {{EC_WORD_FUFUFU, EC_WORD_ELLIPSIS, EC_WORD_WE, EC_WORD_NEVER, EC_WORD_LOSE, EC_WORD_EXCL}, sTowerSpeech_135},
    {{EC_WORD_FUFUFU, EC_WORD_ELLIPSIS, EC_WORD_WE_RE, EC_WORD_TOO_STRONG, EC_WORD_TO, EC_WORD_LOSE}, sTowerSpeech_136},
    {{EC_WORD_WHAT, EC_WORD_HUH_QUES, EC_WORD_ARE, EC_WORD_YOU, EC_WORD_JOKING, EC_WORD_QUES}, sTowerSpeech_137},
    {{EC_WORD_WAAAH, EC_WORD_WAAAH, EC_WORD_OH, EC_WORD_BIG, EC_WORD_SISTER, EC_WORD_EXCL}, sTowerSpeech_138},
    {{EC_WORD_YOU_RE, EC_WORD_OUR, EC_WORD_OPPONENT, EC_WORD_QUES, EC_WORD_PUSHOVER, EC_WORD_HAHAHA}, sTowerSpeech_139},
    {{EC_WORD_HAHAHA, EC_WORD_SORRY, EC_WORD_MY, EC_WORD_FRIEND, EC_WORD_TOUGH, EC_WORD_LOSS}, sTowerSpeech_140},
    {{EC_WORD_YOU_RE, EC_WORD_SERIOUS, EC_WORD_AREN_T, EC_WORD_YOU, EC_WORD_FRIEND, EC_WORD_QUES}, sTowerSpeech_141},
    {{EC_WORD_WON_T, EC_WORD_YOU, EC_WORD_GET, EC_WORD_LOST, EC_WORD_PLEASE, EC_WORD_QUES}, sTowerSpeech_142},
    {{EC_WORD_YOU_RE, EC_WORD_OUR, EC_WORD_FOE, EC_WORD_QUES, EC_WORD_GIGGLE, EC_WORD_ELLIPSIS}, sTowerSpeech_143},
    {{EC_WORD_GIGGLE, EC_WORD_ELLIPSIS, EC_WORD_I_AM, EC_WORD_SO, EC_WORD_SORRY, EC_WORD_UNDEFINED}, sTowerSpeech_144},
    {{EC_WORD_MY, EC_WORD_WORD, EC_WORD_THIS, EC_WORD_IS, EC_WORD_JUST, EC_WORD_INCREDIBLE}, sTowerSpeech_145},
    {{EC_WORD_WE, EC_WORD_NEED, EC_WORD_TO, EC_WORD_TRAIN, EC_WORD_SOME, EC_WORD_MORE}, sTowerSpeech_146},
    {{EC_WORD_ABSOLUTELY, EC_WORD_WE_RE, EC_WORD_GOING, EC_WORD_TO, EC_WORD_WIN, EC_WORD_EXCL}, sTowerSpeech_147},
    {{EC_WORD_YEAH_YEAH, EC_WORD_EXCL_EXCL, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED}, sTowerSpeech_148},
    {{EC_WORD_AWW, EC_WORD_EXCL, EC_WORD_WAAAH, EC_WORD_EXCL_EXCL, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED}, sTowerSpeech_149},
    {{EC_WORD_EXCUSE_ME, EC_WORD_BUT, EC_WORD_YOU_RE, EC_WORD_ALL, EC_WORD_TOO_STRONG, EC_WORD_UNDEFINED}, sTowerSpeech_150},
    {{EC_WORD_CAN, EC_WORD_WE, EC_WORD_WIN, EC_WORD_QUES, EC_WORD_IT_S, EC_WORD_EXCITING}, sTowerSpeech_151},
    {{EC_WORD_YEAH_YEAH, EC_WORD_EXCL_EXCL, EC_WORD_YOU, EC_WORD_MAKE, EC_WORD_ME, EC_WORD_HAPPY}, sTowerSpeech_152},
    {{EC_WORD_YOU, EC_WORD_SHOULD, EC_WORD_NOT, EC_MOVE2(BEAT_UP), EC_WORD_ON, EC_WORD_CHILDREN}, sTowerSpeech_153},
    {{EC_WORD_I_AM, EC_WORD_A_LITTLE, EC_WORD_POKEMON, EC_WORD_GIRL, EC_WORD_HERE_I_COME, EC_WORD_EXCL}, sTowerSpeech_154},
    {{EC_WORD_WAAAH, EC_WORD_EXCL, EC_WORD_DID, EC_WORD_I, EC_WORD_WIN, EC_WORD_QUES}, sTowerSpeech_155},
    {{EC_WORD_OH_DEAR, EC_WORD_ELLIPSIS, EC_WORD_I, EC_WORD_COULDN_T, EC_WORD_WIN, EC_WORD_ELLIPSIS}, sTowerSpeech_156},
    {{EC_WORD_YOU_RE, EC_WORD_A, EC_WORD_NICE, EC_WORD_TRAINER, EC_WORD_THANK_YOU, EC_WORD_EXCL}, sTowerSpeech_157},
    {{EC_WORD_HELLO, EC_WORD_THERE, EC_WORD_I_AM, EC_WORD_A, EC_WORD_POKEMON, EC_WORD_LADY}, sTowerSpeech_158},
    {{EC_WORD_OH, EC_WORD_MY, EC_WORD_MY, EC_WORD_ELLIPSIS, EC_WORD_I_AM, EC_WORD_SORRY}, sTowerSpeech_159},
    {{EC_WORD_YOU_RE, EC_WORD_BETTER, EC_WORD_THAN, EC_WORD_A, EC_WORD_POKEMON, EC_WORD_LADY}, sTowerSpeech_160},
    {{EC_WORD_HOHOHO, EC_WORD_THANK_YOU, EC_WORD_FOR, EC_WORD_AN, EC_WORD_AMUSING, EC_WORD_BATTLE}, sTowerSpeech_161},
    {{EC_WORD_A, EC_WORD_POKEMON, EC_WORD_HEROINE, EC_WORD_THAT_S, EC_WORD_WHAT, EC_WORD_I_AM}, sTowerSpeech_162},
    {{EC_WORD_AHAHA, EC_WORD_NO, EC_WORD_WAY, EC_WORD_YOU_RE, EC_WORD_TOO_WEAK, EC_WORD_SERIOUSLY}, sTowerSpeech_163},
    {{EC_WORD_WHY, EC_WORD_QUES_EXCL, EC_WORD_YOU, EC_WORD_SHOULD, EC_WORD_NOT, EC_WORD_LIE}, sTowerSpeech_164},
    {{EC_WORD_NICE, EC_WORD_BATTLE, EC_WORD_THANKS, EC_WORD_FOR, EC_WORD_ENTERTAINING, EC_WORD_ME}, sTowerSpeech_165},
    {{EC_WORD_TAKE, EC_WORD_THINGS, EC_WORD_EASY, EC_WORD_ELLIPSIS, EC_WORD_THAT_S, EC_WORD_IMPORTANT}, sTowerSpeech_166},
    {{EC_WORD_YOU, EC_WORD_LOSE, EC_WORD_IF, EC_WORD_YOU, EC_WORD_GIVE_UP, EC_WORD_EXCL}, sTowerSpeech_167},
    {{EC_WORD_OOPS, EC_WORD_YOU, EC_WORD_GOT, EC_WORD_AN, EC_WORD_EASY, EC_WORD_WIN}, sTowerSpeech_168},
    {{EC_WORD_I, EC_WORD_DON_T, EC_MOVE(GRUDGE), EC_WORD_YOU, EC_WORD_BUT, EC_WORD_ELLIPSIS}, sTowerSpeech_169},
    {{EC_WORD_MY, EC_WORD_FISHING, EC_WORD_FASHION, EC_WORD_APPEAL, EC_WORD_IS, EC_WORD_FANTASTIC}, sTowerSpeech_170},
    {{EC_WORD_MY, EC_WORD_FANTASTIC, EC_WORD_FASHION, EC_WORD_APPEAL, EC_WORD_WINS, EC_WORD_OUT}, sTowerSpeech_171},
    {{EC_WORD_UH_OH, EC_WORD_ELLIPSIS, EC_WORD_I, EC_WORD_SEE, EC_WORD_I, EC_WORD_LOST}, sTowerSpeech_172},
    {{EC_WORD_FASHION, EC_WORD_APPEAL, EC_WORD_WON_T, EC_WORD_GET, EC_WORD_ME, EC_WORD_WINS}, sTowerSpeech_173},
    {{EC_WORD_HMM, EC_WORD_QUES, EC_WORD_ARE, EC_WORD_YOU, EC_WORD_SKILLED, EC_WORD_QUES}, sTowerSpeech_174},
    {{EC_WORD_I, EC_WORD_SEE, EC_WORD_I, EC_WORD_WASN_T, EC_WORD_RIGHT, EC_WORD_ELLIPSIS}, sTowerSpeech_175},
    {{EC_WORD_YOU, EC_WORD_TRULY, EC_WORD_ARE, EC_WORD_A, EC_WORD_MASTER, EC_WORD_TRAINER}, sTowerSpeech_176},
    {{EC_WORD_I_AM, EC_WORD_SORRY, EC_WORD_THAT, EC_WORD_I_WAS, EC_WORD_YOUR, EC_WORD_OPPONENT}, sTowerSpeech_177},
    {{EC_WORD_LET_S, EC_WORD_HAVE, EC_WORD_AN, EC_MOVE2(EXPLOSION), EC_WORD_PARTY, EC_WORD_EXCL}, sTowerSpeech_178},
    {{EC_WORD_CONGRATS, EC_WORD_FOR, EC_WORD_YOUR, EC_WORD_LOSS, EC_WORD_PARTY, EC_WORD_KID}, sTowerSpeech_179},
    {{EC_WORD_NICE, EC_MOVE(SELF_DESTRUCT), EC_WORD_THERE, EC_WORD_EXCL, EC_WORD_YOU_RE, EC_WORD_PERFECT}, sTowerSpeech_180},
    {{EC_WORD_WANT, EC_WORD_TO, EC_WORD_PARTY, EC_WORD_SOME, EC_WORD_MORE, EC_WORD_QUES}, sTowerSpeech_181},
    {{EC_WORD_HERE_IT_IS, EC_MOVE2(THUNDER_WAVE), EC_WORD_DON_T, EC_MOVE2(WRAP), EC_WORD_ME, EC_WORD_EXCL}, sTowerSpeech_182},
    {{EC_WORD_ACCEPT, EC_WORD_MY, EC_MOVE2(PRESENT), EC_WORD_OF, EC_MOVE2(THUNDER_WAVE), EC_WORD_EXCL}, sTowerSpeech_183},
    {{EC_MOVE2(WRAP), EC_MOVE(BIND), EC_WORD_ELECTRIC, EC_MOVE2(WHIRLWIND), EC_WORD_SPIRALING, EC_WORD_AROUND}, sTowerSpeech_184},
    {{EC_MOVE2(WHIRLWIND), EC_WORD_SPIRALING, EC_WORD_UNDEFINED, EC_WORD_UNDEFINED, EC_WORD_SPIRALING, EC_MOVE2(WHIRLWIND)}, sTowerSpeech_185},
    {{EC_WORD_THIS, EC_WORD_POWER, EC_WORD_IS, EC_WORD_NOW, EC_WORD_COMPLETE, EC_WORD_EXCL}, sTowerSpeech_186},
    {{EC_WORD_NO, EC_WORD_KEEN_EYE, EC_WORD_CAN, EC_WORD_STOP, EC_WORD_MY, EC_WORD_POWER}, sTowerSpeech_187},
    {{EC_WORD_HERE_IT_IS, EC_WORD_EXCL, EC_MOVE(KINESIS), EC_WORD_EXCL, EC_WORD_ELLIPSIS, EC_WORD_WHAT}, sTowerSpeech_188},
    {{EC_WORD_I, EC_WORD_WILL, EC_WORD_MAKE, EC_WORD_THE, EC_MOVE(KINESIS), EC_WORD_HALL_OF_FAME}, sTowerSpeech_189},
    {{EC_WORD_HERE_GOES, EC_WORD_MY, EC_WORD_DIGITAL, EC_WORD_ROMANTIC, EC_WORD_HERO, EC_WORD_STRATEGY}, sTowerSpeech_190},
    {{EC_WORD_THAT_S, EC_WORD_THE, EC_WORD_DIGITAL, EC_WORD_HYPER, EC_WORD_MODE, EC_WORD_POWER}, sTowerSpeech_191},
    {{EC_WORD_MY, EC_WORD_PERFECT, EC_WORD_STRATEGY, EC_WORD_WAS, EC_MOVE2(BEAT_UP), EC_WORD_QUES}, sTowerSpeech_192},
    {{EC_WORD_MY, EC_WORD_INVINCIBLE, EC_WORD_STRATEGY, EC_WORD_WAS, EC_WORD_DESTROYED, EC_WORD_ELLIPSIS}, sTowerSpeech_193},
    {{EC_WORD_MASTER, EC_WORD_COMPLETE, EC_WORD_FASHION, EC_WORD_SYSTEM, EC_WORD_START, EC_WORD_EXCL}, sTowerSpeech_194},
    {{EC_WORD_THAT_S_IT_EXCL, EC_WORD_THE, EC_WORD_POWER, EC_WORD_OF, EC_WORD_OUR, EC_WORD_SYSTEM}, sTowerSpeech_195},
    {{EC_WORD_OKAY, EC_WORD_EXCL, EC_MOVE(THUNDERBOLT), EC_WORD_RUN_AWAY, EC_WORD_SYSTEM, EC_WORD_START}, sTowerSpeech_196},
    {{EC_WORD_GO, EC_WORD_ON, EC_WORD_PLEASE, EC_WORD_EXCL, EC_WORD_TCH, EC_WORD_ELLIPSIS}, sTowerSpeech_197},
    {{EC_WORD_IT_S, EC_WORD_GOING, EC_WORD_TO, EC_WORD_GET, EC_WORD_AWFULLY, EC_WORD_COLD}, sTowerSpeech_198},
    {{EC_WORD_THAT_S, EC_WORD_THAT, EC_WORD_MAN, EC_WORD_I_AM, EC_WORD_COLD, EC_WORD_EXCL}, sTowerSpeech_199},
    {{EC_WORD_I, EC_WORD_CAN_T_WIN, EC_WORD_IN, EC_WORD_THIS, EC_MOVE(SHEER_COLD), EC_WORD_ELLIPSIS}, sTowerSpeech_200},
    {{EC_WORD_THIS, EC_MOVE(SHEER_COLD), EC_WORD_HAS, EC_WORD_ME, EC_WORD_FEELING, EC_WORD_SHAKY}, sTowerSpeech_201},
    {{EC_WORD_OUR, EC_WORD_SWIFT_SWIM, EC_WORD_LEFT, EC_WORD_ME, EC_WORD_FEELING, EC_WORD_COLD}, sTowerSpeech_202},
    {{EC_WORD_I, EC_WORD_WON, EC_WORD_BUT, EC_WORD_I_AM, EC_WORD_NOT, EC_WORD_HOT}, sTowerSpeech_203},
    {{EC_WORD_I_AM, EC_WORD_HUNGRY, EC_WORD_FOR, EC_WORD_ANY, EC_WORD_HOT, EC_WORD_EATS}, sTowerSpeech_204},
    {{EC_WORD_SISTER, EC_WORD_I, EC_WORD_NEED, EC_WORD_SOMETHING, EC_WORD_HOT, EC_WORD_PLEASE}, sTowerSpeech_205},
    {{EC_WORD_WELCOME, EC_WORD_TO, EC_WORD_OUR, EC_WORD_LOVEY_DOVEY, EC_MOVE2(THUNDER_WAVE), EC_MOVE(SANDSTORM)}, sTowerSpeech_206},
    {{EC_WORD_LALALA, EC_WORD_LALALA, EC_WORD_OUR, EC_WORD_LOVEY_DOVEY, EC_WORD_LALALA, EC_WORD_LIFE}, sTowerSpeech_207},
    {{EC_WORD_I, EC_WORD_NEED, EC_WORD_TO, EC_WORD_LOSE, EC_WORD_MY, EC_MOVE2(FRUSTRATION)}, sTowerSpeech_208},
    {{EC_WORD_YOU_RE, EC_WORD_JUST, EC_WORD_A_LITTLE, EC_WORD_KID, EC_WORD_AHAHA, EC_WORD_EXCL}, sTowerSpeech_209},
    {{EC_WORD_I_AM, EC_WORD_PLUS, EC_WORD_YOU_RE, EC_WORD_MINUS, EC_WORD_LOVEY_DOVEY, EC_WORD_MAGNET_PULL}, sTowerSpeech_210},
    {{EC_WORD_DON_T, EC_WORD_STOP, EC_WORD_OUR, EC_WORD_LOVEY_DOVEY, EC_WORD_LOCOMOTIVE, EC_WORD_EXCL}, sTowerSpeech_211},
    {{EC_WORD_HIS, EC_WORD_CRY, EC_WORD_HAS, EC_WORD_CUTE_CHARM, EC_WORD_TOO, EC_WORD_EXCL}, sTowerSpeech_212},
    {{EC_WORD_YOU, EC_WORD_HAVE, EC_WORD_TIME, EC_WORD_TO, EC_WORD_TALK, EC_WORD_QUES}, sTowerSpeech_213},
    {{EC_WORD_LALALA, EC_WORD_LET_S, EC_MOVE(SING), EC_WORD_ABOUT, EC_WORD_ELECTRIC, EC_WORD_POWER}, sTowerSpeech_214},
    {{EC_WORD_STATIC, EC_WORD_IS, EC_WORD_ELECTRIC, EC_WORD_YES, EC_WORD_IT, EC_WORD_IS}, sTowerSpeech_215},
    {{EC_WORD_ELECTRIC, EC_WORD_ABOUT, EC_WORD_MY, EC_WORD_DIGITAL, EC_WORD_TELEVISION, EC_WORD_I_AM}, sTowerSpeech_216},
    {{EC_WORD_ELECTRIC, EC_WORD_EXCL, EC_WORD_IT_S, EC_WORD_A, EC_WORD_NATURAL, EC_WORD_POWER}, sTowerSpeech_217},
    {{EC_WORD_A, EC_MOVE(THUNDERBOLT), EC_WORD_IS, EC_WORD_ELECTRIC, EC_WORD_TOO, EC_WORD_EXCL}, sTowerSpeech_218},
    {{EC_WORD_ELECTRIC, EC_WORD_EXCL, EC_WORD_IT_S, EC_WORD_ABOUT, EC_WORD_WIRELESS, EC_WORD_LINK}, sTowerSpeech_219},
    {{EC_WORD_ELECTRIC, EC_WORD_EXCL, EC_WORD_IT_S, EC_WORD_A, EC_WORD_TREASURE, EC_WORD_EXCL}, sTowerSpeech_220},
    {{EC_MOVE2(THUNDER_SHOCK), EC_WORD_IS, EC_WORD_ELECTRIC, EC_WORD_YOU, EC_WORD_KNOW, EC_WORD_QUES}, sTowerSpeech_221},
    {{EC_WORD_ELECTRIC, EC_WORD_EXCL, EC_MOVE2(FLASH), EC_MOVE2(FLASH), EC_MOVE2(FLASH), EC_WORD_EXCL_EXCL}, sTowerSpeech_222},
    {{EC_WORD_ALL, EC_WORD_TOGETHER, EC_WORD_NOW, EC_WORD_EXCL, EC_MOVE(SPARK), EC_MOVE(SPARK)}, sTowerSpeech_223},
    {{EC_WORD_I_AM, EC_WORD_THE, EC_WORD_GROUP, EC_WORD_LEADER, EC_WORD_EXCL, EC_WORD_UNDEFINED}, sTowerSpeech_224},
    {{EC_WORD_WHAT, EC_WORD_AM, EC_WORD_I, EC_WORD_LEADER, EC_WORD_OF, EC_WORD_QUES}, sTowerSpeech_225},
    {{EC_WORD_I_AM, EC_WORD_NO, EC_WORD_LEADER, EC_WORD_IT_S, EC_WORD_A_LITTLE, EC_WORD_LIE}, sTowerSpeech_226},
    {{EC_WORD_HEY, EC_WORD_EXCL, EC_WORD_THE, EC_WORD_GROUND, EC_WORD_IS, EC_WORD_SLIMY}, sTowerSpeech_227},
    {{EC_WORD_I_AM, EC_WORD_REALLY, EC_WORD_THE, EC_WORD_NO_1, EC_WORD_TRAINER, EC_WORD_HERE}, sTowerSpeech_228},
    {{EC_WORD_NEVER, EC_WORD_SAID, EC_WORD_WHAT, EC_WORD_I_AM, EC_WORD_NO_1, EC_WORD_AT}, sTowerSpeech_229},
    {{EC_WORD_NEXT, EC_WORD_TIME, EC_WORD_I, EC_WORD_WILL, EC_WORD_BE, EC_WORD_OVERWHELMING}, sTowerSpeech_230},
    {{EC_WORD_YOU, EC_MOVE2(SPIT_UP), EC_WORD_ME, EC_WORD_AS_IF, EC_WORD_I_AM, EC_WORD_NOTHING}, sTowerSpeech_231},
    {{EC_WORD_I_AM, EC_WORD_THE, EC_MOVE2(MILK_DRINK), EC_WORD_WORLD, EC_WORD_LEADER, EC_WORD_EXCL}, sTowerSpeech_232},
    {{EC_WORD_I_VE, EC_WORD_WON, EC_WORD_THIS, EC_MOVE2(MILK_DRINK), EC_WORD_MATCH, EC_WORD_EXCL}, sTowerSpeech_233},
    {{EC_WORD_I, EC_WORD_CAN_T, EC_WORD_DRINK, EC_WORD_ANY, EC_WORD_MORE, EC_WORD_DRINKS}, sTowerSpeech_234},
    {{EC_WORD_WHOAH, EC_WORD_EXCL, EC_WORD_I_AM, EC_WORD_DROOLING, EC_WORD_ALL, EC_WORD_OVER}, sTowerSpeech_235},
};
