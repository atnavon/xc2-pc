namespace BuildSetup
{
	internal record MenuText(int Style, params string[] Texts)
	{
		public string Get(string language)
		{
			var index = Array.IndexOf(MenuTextList.Languages, language);

			return Texts[index < Texts.Length ? Math.Max(index, 0) : 0];
		}
	}

	internal static class MenuTextList
	{
		public const string SHEET_NAME = "menu_pc_ms";

		public static string[] Languages { get; } = ["gb", "fr", "ge", "it", "sp", "jp", "cn", "tw", "kr"];

		public static MenuText[] Texts { get; } =
		[
			new(25, "HDR"),
			new(25, "Window Mode", "Mode d'affichage", "Fenstermodus", "Modalità finestra", "Modo de ventana", "ウィンドウモード", "窗口模式", "視窗模式", "창 모드"),
			new(25, "Frame Rate Limit", "Limite d'images par seconde", "Bildraten-Limit", "Limite di fotogrammi", "Límite de fotogramas", "フレームレート上限", "帧率上限", "影格率上限", "프레임 레이트 제한"),
			new(25, "Upscaling Method", "Méthode d'upscaling", "Upscaling-Methode", "Metodo di upscaling", "Método de reescalado", "アップスケール方式", "超分辨率方式", "超解析度方式", "업스케일링 방식"),
			new(25, "Upscaling Quality", "Qualité de l'upscaling", "Upscaling-Qualität", "Qualità dell'upscaling", "Calidad del reescalado", "アップスケール品質", "超分辨率质量", "超解析度品質", "업스케일링 품질"),
			new(25, "Frame Generation", "Génération d'images", "Bildgenerierung", "Generazione di fotogrammi", "Generación de fotogramas", "フレーム生成", "帧生成", "影格生成", "프레임 생성"),
			new(25, "Shadow Quality", "Qualité des ombres", "Schattenqualität", "Qualità delle ombre", "Calidad de las sombras", "影の品質", "阴影质量", "陰影品質", "그림자 품질"),
			new(25, "Reflection Quality", "Qualité des reflets", "Reflexionsqualität", "Qualità dei riflessi", "Calidad de los reflejos", "反射の品質", "反射质量", "反射品質", "반사 품질"),
			new(25, "Post-Processing Quality", "Qualité du post-traitement", "Nachbearbeitungsqualität", "Qualità della post-elaborazione", "Calidad del posprocesado", "ポストプロセスの品質", "后期处理质量", "後處理品質", "후처리 품질"),
			new(25, "Environment Quality", "Qualité de l'environnement", "Umgebungsqualität", "Qualità dell'ambiente", "Calidad del entorno", "環境の品質", "环境质量", "環境品質", "환경 품질"),
			new(25, "Cloud Quality", "Qualité des nuages", "Wolkenqualität", "Qualità delle nuvole", "Calidad de las nubes", "雲の品質", "云层质量", "雲層品質", "구름 품질"),
			new(25, "Calibration", "Calibrage", "Kalibrierung", "Calibrazione", "Calibración", "キャリブレーション", "校准", "校準", "캘리브레이션"),
			new(25, "Highlight Intensity", "Intensité des hautes lumières", "Intensität der Glanzlichter", "Intensità delle alte luci", "Intensidad de las altas luces", "ハイライトの強さ", "高光强度", "亮部強度", "하이라이트 강도"),
			new(25, "Paper White", "Blanc de référence", "Papierweiß", "Bianco carta", "Blanco papel", "ペーパーホワイト", "纸白亮度", "紙白亮度", "페이퍼 화이트"),
			new(25, "Peak Brightness", "Luminosité maximale", "Maximale Helligkeit", "Luminosità massima", "Brillo máximo", "最大輝度", "最大亮度", "最大亮度", "최대 밝기"),
			new(37, "HDR Calibration", "Calibrage HDR", "HDR-Kalibrierung", "Calibrazione HDR", "Calibración HDR", "HDR調整", "HDR校准", "HDR校準", "HDR 조정"),
			new(25, "Toggle high dynamic range output.", "Activez ou désactivez l'affichage\nà grande plage dynamique.", "Schalte die Ausgabe mit hohem\nDynamikumfang ein oder aus.", "Attiva o disattiva l'uscita ad alta\ngamma dinamica.", "Activa o desactiva la salida de alto\nrango dinámico.", "ハイダイナミックレンジ出力の\nON/OFFの設定が可能です", "能够设定高动态范围输出的ON/OFF", "能夠設定高動態範圍輸出的ON/OFF", "하이 다이내믹 레인지 출력의\n켜기 / 끄기를 설정할 수 있습니다"),
			new(25, "Show the game in a window,\nor borderless on the whole screen.", "Affichez le jeu dans une fenêtre\nou sans bordure en plein écran.", "Zeige das Spiel in einem Fenster oder\nrandlos auf dem ganzen Bildschirm an.", "Mostra il gioco in una finestra o\nsenza bordi a schermo intero.", "Muestra el juego en una ventana o\nsin bordes a pantalla completa.", "ゲームをウィンドウで表示するか\n枠なしで全画面に表示するか設定できます", "能够设定以窗口显示游戏\n或以无边框方式全屏显示", "能夠設定以視窗顯示遊戲\n或以無邊框方式全螢幕顯示", "게임을 창으로 표시할지 테두리 없이\n전체 화면으로 표시할지 설정할 수 있습니다"),
			new(25, "Adjust the maximum frame rate.", "Ajustez le nombre maximal d'images\npar seconde.", "Bestimme die maximale Bildrate.", "Regola la frequenza massima dei\nfotogrammi.", "Ajusta la frecuencia máxima\nde fotogramas.", "フレームレートの上限を調整できます", "能够调整帧率的上限", "能夠調整影格率的上限", "프레임 레이트의 상한을\n조정할 수 있습니다"),
			new(25, "Select the method used for anti-aliasing\nand upscaling.", "Choisissez la méthode d'anticrénelage\net d'upscaling.", "Wähle die Methode für Kantenglättung\nund Upscaling.", "Scegli il metodo di anti-aliasing\ne upscaling.", "Elige el método de suavizado de bordes\ny reescalado.", "アンチエイリアスとアップスケールの\n方式を設定できます", "能够设定抗锯齿和\n超分辨率的方式", "能夠設定反鋸齒和\n超解析度的方式", "안티에일리어싱과 업스케일링의\n방식을 설정할 수 있습니다"),
			new(25, "Render at a lower resolution and upscale\nthe image to improve performance.", "Réduisez la résolution de rendu pour\naméliorer les performances.", "Berechne das Bild in niedrigerer Auf-\nlösung, um die Leistung zu verbessern.", "Riduci la risoluzione di rendering per\nmigliorare le prestazioni.", "Reduce la resolución de renderizado\npara mejorar el rendimiento.", "低い解像度で描画した画像を拡大して\nパフォーマンスを向上させます", "以较低的分辨率渲染并放大画面\n从而提升性能", "以較低的解析度繪製並放大畫面\n藉此提升效能", "낮은 해상도로 그린 화면을 확대하여\n성능을 향상시킵니다"),
			new(25, "Add extra frames for smoother motion.", "Ajoutez des images pour la fluidité.", "Erzeuge Bilder für flüssige Bewegungen.", "Genera fotogrammi per maggiore fluidità.", "Genera fotogramas para mayor fluidez.", "フレームの追加生成を設定できます", "能够设定帧生成的方式", "能夠設定影格生成的方式", "프레임 생성 방식을 설정할 수 있습니다"),
			new(25, "Adjust the quality of shadows.", "Ajustez la qualité des ombres.", "Bestimme die Qualität der Schatten.", "Regola la qualità delle ombre.", "Ajusta la calidad de las sombras.", "影の品質を調整できます", "能够调整阴影的质量", "能夠調整陰影的品質", "그림자의 품질을 조정할 수 있습니다"),
			new(25, "Adjust the quality of reflections.", "Ajustez la qualité des reflets.", "Bestimme die Qualität der Reflexionen.", "Regola la qualità dei riflessi.", "Ajusta la calidad de los reflejos.", "反射の品質を調整できます", "能够调整反射的质量", "能夠調整反射的品質", "반사의 품질을 조정할 수 있습니다"),
			new(25, "Adjust the quality of post-processing.", "Ajustez la qualité du post-traitement.", "Bestimme die Qualität der\nNachbearbeitung.", "Regola la qualità della\npost-elaborazione.", "Ajusta la calidad del posprocesado.", "ポストプロセスの品質を調整できます", "能够调整后期处理的质量", "能夠調整後處理的品質", "후처리의 품질을 조정할 수 있습니다"),
			new(25, "Adjust the quality of environment.", "Ajustez la qualité de l'environnement.", "Bestimme die Qualität der Umgebung.", "Regola la qualità dell'ambiente.", "Ajusta la calidad del entorno.", "環境の品質を調整できます", "能够调整环境的质量", "能夠調整環境的品質", "환경의 품질을 조정할 수 있습니다"),
			new(25, "Adjust the quality of clouds.", "Ajustez la qualité des nuages.", "Bestimme die Qualität der Wolken.", "Regola la qualità delle nuvole.", "Ajusta la calidad de las nubes.", "雲の品質を調整できます", "能够调整云层的质量", "能夠調整雲層的品質", "구름의 품질을 조정할 수 있습니다"),
			new(25, "Use the Windows HDR settings,\nor adjust them manually.", "Utilisez les paramètres HDR de Windows\nou ajustez-les manuellement.", "Nutze die HDR-Einstellungen von\nWindows oder passe sie manuell an.", "Usa le impostazioni HDR di Windows\no regolale manualmente.", "Usa los ajustes HDR de Windows\no cámbialos manualmente.", "WindowsのHDR設定を使用するか\n手動で調整するかを設定できます", "使用Windows的HDR设定\n或手动进行调整", "使用Windows的HDR設定\n或手動進行調整", "Windows의 HDR 설정을 사용할지\n수동으로 조정할지 설정할 수 있습니다"),
			new(25, "Adjust the intensity of highlights.", "Ajustez l'intensité des hautes lumières.", "Bestimme die Stärke der Glanzlichter.", "Regola l'intensità delle alte luci.", "Ajusta la intensidad de las altas luces.", "ハイライトの強さを調整できます", "能够调整高光的强度", "能夠調整亮部的強度", "하이라이트의 강도를 조정할 수 있습니다"),
			new(25, "Adjust the brightness of white surfaces.", "Ajustez l'éclat des surfaces blanches.", "Bestimme die Helligkeit weißer Flächen.", "Regola la luminosità delle aree bianche.", "Ajusta el brillo de las zonas blancas.", "白い部分の明るさを調整できます", "能够调整白色部分的亮度", "能夠調整白色部分的亮度", "흰색 부분의 밝기를 조정할 수 있습니다"),
			new(25, "Match the maximum display brightness.", "Indiquez la luminosité max. de l'écran.", "Gib die maximale Displayhelligkeit an.", "Imposta la luminosità max. dello schermo.", "Indica el brillo máximo de la pantalla.", "ディスプレイの最大輝度に合わせます", "请与显示器的最大亮度保持一致", "請與顯示器的最大亮度保持一致", "디스플레이의 최대 밝기에 맞춰 주십시오"),
			new(35, "Off", "Désactivé", "Aus", "Disattiva", "No", "オフ", "关闭", "關閉", "끄기"),
			new(35, "On", "Activé", "Ein", "Attiva", "Sí", "オン", "开启", "打開", "켜기"),
			new(35, "Windowed", "Fenêtré", "Fenster", "Finestra", "Ventana", "ウィンドウ", "窗口", "視窗", "창"),
			new(35, "Borderless", "Sans bordure", "Randlos", "Senza bordi", "Sin bordes", "ボーダーレス", "无边框", "無邊框", "테두리 없음"),
			new(35, "30 FPS"),
			new(35, "60 FPS"),
			new(35, "120 FPS"),
			new(35, "144 FPS"),
			new(35, "TAA"),
			new(35, "DLSS"),
			new(35, "FSR"),
			new(35, "Ultra Performance", "Ultra-performances", "Ultra-Leistung", "Ultra prestazioni", "Ultrarrendimiento", "超性能優先", "超级性能", "超級效能", "울트라 성능"),
			new(35, "Performance", "Performances", "Leistung", "Prestazioni", "Rendimiento", "性能優先", "性能", "效能", "성능"),
			new(35, "Balanced", "Équilibré", "Ausgeglichen", "Bilanciato", "Equilibrado", "バランス", "平衡", "平衡", "균형"),
			new(35, "Quality", "Qualité", "Qualität", "Qualità", "Calidad", "画質優先", "质量", "品質", "품질"),
			new(35, "Native", "Natif", "Nativ", "Nativo", "Nativo", "ネイティブ", "原生", "原生", "네이티브"),
			new(35, "Low", "Faible", "Niedrig", "Bassa", "Baja", "低", "低", "低", "낮음"),
			new(35, "Medium", "Moyenne", "Mittel", "Media", "Media", "中", "中", "中", "보통"),
			new(35, "High", "Élevée", "Hoch", "Alta", "Alta", "高", "高", "高", "높음"),
			new(35, "Ultra", "Ultra", "Ultra", "Ultra", "Ultra", "最高", "超高", "超高", "매우 높음"),
			new(35, "Auto", "Automatique", "Automatisch", "Automatico", "Automático", "オート", "自动", "自動", "자동"),
			new(35, "Manual", "Manuel", "Manuell", "Manuale", "Manual", "マニュアル", "手动", "手動", "수동"),
			new(25, "%", " %", " %", "%", " %", "%", "%", "%", "%"),
			new(25, " nits", " nits", " Nits", " nit", " nits", " nits", " nits", " nits", " nits"),
			new(119, "Brightness", "Luminosité", "Helligkeit", "Luminosità", "Brillo", "明るさ", "亮度", "亮度", "밝기"),
			new(119, "Calibrate", "Calibrer", "Kalibrieren", "Calibra", "Calibrar", "調整", "校准", "校準", "조정"),
			new(36, "Quit Game", "Quitter le jeu", "Spiel beenden", "Esci dal gioco", "Salir del juego", "Quit Game", "Quit Game", "Quit Game", "Quit Game"),
			new(25, "Language", "Langue", "Sprache", "Lingua", "Idioma", "言語", "语言", "語言", "언어"),
			new(25, "Select the language of the text.", "Choisissez la langue des textes.", "Wähle die Sprache der Texte.", "Scegli la lingua dei testi.", "Elige el idioma de los textos.", "テキストの言語を設定できます", "能够设定文字的语言", "能夠設定文字的語言", "텍스트의 언어를 설정할 수 있습니다"),
			new(35, "English"),
			new(35, "Français", "Français", "Français", "Français", "Français", "Français", "法语", "法語", "프랑스어"),
			new(35, "Deutsch"),
			new(35, "Italiano"),
			new(35, "Español", "Español", "Español", "Español", "Español", "Español", "西班牙语", "西班牙語", "스페인어"),
			new(35, "日本語", "日本語", "日本語", "日本語", "日本語", "日本語", "日语", "日語", "일본어"),
			new(35, "中文 (CN)", "中文 (CN)", "中文 (CN)", "中文 (CN)", "中文 (CN)", "簡体中文", "简体中文", "簡體中文", "중국어 (간체)"),
			new(35, "中文 (TW)", "中文 (TW)", "中文 (TW)", "中文 (TW)", "中文 (TW)", "繁体中文", "繁体中文", "繁體中文", "중국어 (번체)"),
			new(20, "Exit", "Quitter", "Beenden", "Esci", "Salir", "終了", "结束", "結束", "종료"),
			new(168, "Exit the game.", "Quittez la partie.", "Spiel beenden.", "Esci dalla partita.", "Sal de la partida.", "ゲームを終了します", "结束游戏", "結束遊戲", "게임을 종료합니다"),
			new(64, "Exit the game?\nUnsaved progress will be lost.", "Quitter la partie ?\nLes données non sauvegardées\nseront perdues.", "Spiel beenden?\nNicht gespeicherter Fortschritt\ngeht verloren.", "Vuoi uscire dalla partita?\nI progressi non salvati andranno persi.", "¿Quieres salir de la partida?\nPerderás el progreso\nque no hayas guardado.", "ゲームを終了しますか？\nセーブしていないプレイデータは失われます", "是否结束游戏？\n未保存的游玩数据将会丢失", "要結束遊戲嗎？\n將會失去尚未儲存的遊玩資料", "게임을 종료하시겠습니까?\n저장하지 않은 플레이 데이터는 사라집니다"),
			new(25, "HUD Scale", "Taille de l'interface", "HUD-Größe", "Dimensione interfaccia", "Tamaño de la interfaz", "HUDの大きさ", "HUD大小", "HUD大小", "HUD 크기"),
			new(25, "Adjust the size of the HUD.", "Ajustez la taille de l'interface.", "Bestimme die Größe des HUDs.", "Regola la dimensione dell'interfaccia.", "Ajusta el tamaño de la interfaz.", "HUDの大きさを調整できます", "能够调整HUD的大小", "能夠調整HUD的大小", "HUD의 크기를 조정할 수 있습니다"),
			new(35, "Unlimited", "Illimité", "Unbegrenzt", "Illimitato", "Ilimitado", "無制限", "无限制", "無限制", "제한 없음"),
			new(35, "Korean", "Coréen", "Koreanisch", "Coreano", "Coreano", "韓国語", "韩语", "韓語", "한국어"),
			new(64, "This change will take effect\nafter restarting the game.", "Cette modification prendra effet\naprès le redémarrage du jeu.", "Diese Änderung wird erst nach\neinem Neustart des Spiels wirksam.", "Questa modifica avrà effetto\ndopo il riavvio del gioco.", "Este cambio se aplicará\nal reiniciar el juego.", "この変更は\nゲームを再起動すると反映されます", "此更改将在重新启动游戏后生效", "此變更將在重新啟動遊戲後生效", "이 변경 사항은\n게임을 재시작하면 적용됩니다"),
			new(25, "Only available from the title screen.", "Disponible uniquement à l'écran titre.", "Nur im Titelbildschirm verfügbar.", "Disponibile solo nello schermo del titolo.", "Solo disponible en la pantalla del título.", "タイトル画面でのみ変更できます", "只能在标题画面更改", "只能在標題畫面變更", "타이틀 화면에서만 변경할 수 있습니다"),
			new(57, "Return to Title", "Écran titre", "Titelbildschirm", "Schermo del titolo", "Pantalla del título", "タイトルに戻る", "返回标题画面", "返回標題畫面", "타이틀로 돌아가기"),
			new(57, "Quit Game", "Quitter le jeu", "Spiel beenden", "Esci dal gioco", "Salir del juego", "ゲームを終了", "退出游戏", "結束遊戲", "게임 종료"),
			new(57, "Cancel", "Annuler", "Abbruch", "Annulla", "Cancelar", "キャンセル", "取消", "取消", "취소"),
		];
	}
}
