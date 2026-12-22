- (NSString *)rs_homeSignature {
    return [NSString stringWithFormat:@"%@/%lu/%ld/%d/%d/%d/%d/%@/%@/%@",wq_chosen_language()?:@"",(unsigned long)dm_accent_index(),(long)dm_theme(),dm_glass_enabled(),dm_colored_icons(),rs_enabled(@"RSRoyalAppearanceExpanded",YES),rs_enabled(@"RSRoyalExtraColors",NO),rs_home_license_summary(),_availableVersion?:@"",UIDevice.currentDevice.systemVersion];
}
- (UIView *)homeHeader
{
    rs_weather_defaults();
    __weak typeof(self) weakSelf = self;
    UIColor *accent=dm_accent_color();
    NSMutableArray<UIView *> *items=[NSMutableArray new];
    void (^refresh)(void)=^{
        typeof(self) me=weakSelf; if(!me)return;
        dm_apply_appearance(me.view.window);
        dm_style_table(me.tableView);
        me.tableView.tableHeaderView=[me homeHeader];
        [me.tableView reloadData];
        rs_attach_atmosphere(me.navigationController.view);
    };

    // Announcement is the first card on Inicio, above the dragon hero.
    // Its content only comes from an actually published server announcement.
    NSString *cachedHeadline=[NSUserDefaults.standardUserDefaults stringForKey:@"RSRoyalAnnouncementTitle"]?:@"";
    UIColor *announcementTone=rs_hex(0x42C8FF);
    UIButton *announcement=rs_card(cachedHeadline.length?cachedHeadline:rs_tr(@"Novedades RS",@"RS announcements"),cachedHeadline.length?rs_tr(@"Toca para ver el comunicado",@"Tap to read the announcement"):rs_tr(@"Abre Novedades",@"Open News"),@"megaphone.fill",announcementTone,YES,^{rs_open_news(weakSelf);});
    announcement.layer.shadowColor=announcementTone.CGColor;announcement.layer.shadowOpacity=.22;announcement.layer.shadowRadius=9;
    NSLayoutConstraint *announcementHeight=[announcement.heightAnchor constraintEqualToConstant:66];announcementHeight.priority=999;announcementHeight.active=YES;
    [items addObject:announcement];
    UIView *hero=rs_hero(wq_device_line(),accent,nil,^{rs_open_news(weakSelf);});
    [items addObject:hero];
    // Refresh the announcement label in-place. Do not resize the root header
    // from an asynchronous callback during navigation/login.
    __weak UIButton *weakAnnouncement=announcement;
    NSTimeInterval lastNews=[NSUserDefaults.standardUserDefaults doubleForKey:@"RSRoyalAnnouncementCheckedAt"];
    if(NSDate.date.timeIntervalSince1970-lastNews>300)rs_cloud_json(@"/v1/royal-announcement",NO,^(NSDictionary *response){
        UIButton *button=weakAnnouncement;if(!button||!button.window)return;
        NSDictionary *notice=[response[@"announcement"] isKindOfClass:NSDictionary.class]?response[@"announcement"]:nil;
        NSString *headline=[notice[@"title"] isKindOfClass:NSString.class]?notice[@"title"]:@"";
        if(headline.length>46)headline=[[headline substringToIndex:43] stringByAppendingString:@"…"];
        UIButtonConfiguration *cfg=button.configuration;
        cfg.title=headline.length?headline:rs_tr(@"Novedades RS",@"RS announcements");
        cfg.subtitle=headline.length?rs_tr(@"Toca para ver el comunicado",@"Tap to read the announcement"):rs_tr(@"Abre Novedades",@"Open News");
        button.configuration=cfg;
        [NSUserDefaults.standardUserDefaults setObject:headline forKey:@"RSRoyalAnnouncementTitle"];
        [NSUserDefaults.standardUserDefaults setDouble:NSDate.date.timeIntervalSince1970 forKey:@"RSRoyalAnnouncementCheckedAt"];
    });
    // OWNER identity remains available in Perfil; avoid constructing extra
    // constraints while dismissing the license screen.

    UIButton *patch=rs_card(rs_tr(@"Parches",@"Patches"),rs_tr(@"Elegir edición",@"Choose your edition"),@"square.stack.3d.up.fill",accent,YES,^{[weakSelf rs_openEditions];});
    [patch.heightAnchor constraintEqualToConstant:70].active=YES; [items addObject:patch];

    UIButton *license=rs_card(rs_tr(@"Mi licencia",@"My license"),rs_home_license_summary(),@"key.fill",rs_gold(),NO,^{[weakSelf rs_openLicense];});
    UIButton *versions=rs_card(rs_tr(@"Sistema iOS",@"iOS system"),[NSString stringWithFormat:rs_tr(@"iOS %@ · Ver detalles",@"iOS %@ · View details"),UIDevice.currentDevice.systemVersion],@"iphone",rs_hex(0x4FCBFF),NO,^{[weakSelf rs_openDevice];});
    versions.layer.shadowColor=rs_hex(0x42BCFF).CGColor;versions.layer.shadowOpacity=.27;versions.layer.shadowRadius=9;
    UIStackView *info=rs_stack(@[license,versions],NO,8); info.distribution=UIStackViewDistributionFillEqually; [info.heightAnchor constraintEqualToConstant:64].active=YES; [items addObject:info];

    UIButtonConfiguration *acfg=[UIButtonConfiguration plainButtonConfiguration];
    acfg.title=rs_tr(@"Apariencia",@"Appearance"); acfg.image=[UIImage systemImageNamed:@"paintpalette"]; acfg.imagePadding=7; acfg.baseForegroundColor=UIColor.whiteColor;
    UIButton *appearance=[UIButton buttonWithConfiguration:acfg primaryAction:[UIAction actionWithHandler:^(UIAction *__unused a){
        BOOL expanded=rs_enabled(@"RSRoyalAppearanceExpanded",YES);
        rs_set_effect(@"RSRoyalAppearanceExpanded",!expanded);refresh();
    }]];
    appearance.contentHorizontalAlignment=UIControlContentHorizontalAlignmentLeading;
    [appearance.heightAnchor constraintEqualToConstant:32].active=YES;
    NSMutableArray<UIView *> *appearanceItems=[NSMutableArray arrayWithObject:appearance];
    if (rs_enabled(@"RSRoyalAppearanceExpanded",YES)) {
        BOOL more=rs_enabled(@"RSRoyalExtraColors",NO);
        // Keep visible swatches in an intuitive order so the color selected is
        // the color actually applied: blue, red, green, ice, violet, gold...
        NSArray *paletteOrder=@[@0,@6,@4,@5,@1,@3,@2,@7,@8,@9,@10,@11];
        NSMutableArray<UIButton *> *swatches=[NSMutableArray new];
        for (NSNumber *index in [paletteOrder subarrayWithRange:NSMakeRange(0,more?12:6)]) {
            NSUInteger i=index.unsignedIntegerValue; UIColor *color=dm_accent_colors()[i];
            UIButton *sw=[UIButton buttonWithType:UIButtonTypeCustom]; sw.backgroundColor=color; [sw setBackgroundImage:rs_crystal_surface(color,YES,(NSInteger)i+5) forState:UIControlStateNormal]; sw.clipsToBounds=YES; sw.layer.cornerRadius=10; sw.layer.borderColor=rs_gold().CGColor; sw.layer.borderWidth=dm_accent_index()==i?2.8:1.25; sw.layer.shadowColor=rs_gold().CGColor; sw.layer.shadowOpacity=dm_accent_index()==i?.48:.16; sw.layer.shadowRadius=5;
            if(dm_accent_index()==i)[sw setImage:[UIImage systemImageNamed:@"checkmark.circle.fill"] forState:UIControlStateNormal];
            sw.tintColor=UIColor.whiteColor; sw.accessibilityLabel=@[@"Azul eléctrico",@"Violeta",@"Rosa",@"Dorado",@"Esmeralda",@"Azul hielo",@"Rojo",@"Grafito",@"Ámbar solar",@"Violeta hielo",@"Coral",@"Menta polar"][i];
            [sw addAction:[UIAction actionWithHandler:^(UIAction *__unused a){dm_set_accent_index(i);refresh();}] forControlEvents:UIControlEventTouchUpInside];
            [swatches addObject:sw];
        }
        for(NSUInteger row=0;row<(more?2:1);row++){
            UIStackView *strip=rs_stack([swatches subarrayWithRange:NSMakeRange(row*6,6)],NO,7);strip.distribution=UIStackViewDistributionFillEqually;[strip.heightAnchor constraintEqualToConstant:43].active=YES;[appearanceItems addObject:strip];
        }

        UIButtonConfiguration *mc=[UIButtonConfiguration plainButtonConfiguration];mc.title=more?rs_tr(@"Menos colores",@"Fewer colors"):rs_tr(@"Más colores",@"More colors");mc.image=[UIImage systemImageNamed:more?@"chevron.up":@"chevron.down"];mc.imagePlacement=NSDirectionalRectEdgeTrailing;mc.imagePadding=4;mc.contentInsets=NSDirectionalEdgeInsetsMake(0,0,0,0);mc.baseForegroundColor=accent;
        mc.titleTextAttributesTransformer=^NSDictionary *(NSDictionary *incoming){NSMutableDictionary *a=[incoming mutableCopy];a[NSFontAttributeName]=[UIFont systemFontOfSize:11 weight:UIFontWeightSemibold];return a;};
        UIButton *expand=[UIButton buttonWithConfiguration:mc primaryAction:[UIAction actionWithHandler:^(UIAction *a){(void)a;rs_set_effect(@"RSRoyalExtraColors",!more);refresh();}]];
        [expand.heightAnchor constraintEqualToConstant:18].active=YES;[appearanceItems addObject:expand];
        NSMutableArray<UIView *> *effects=[NSMutableArray new];
        NSArray *choices=@[@[rs_tr(@"Nieve",@"Snow"),@"snowflake",@"RSRoyalSnow"],@[rs_tr(@"Rayos",@"Lightning"),@"bolt.fill",@"RSRoyalLightning"],@[rs_tr(@"Lluvia",@"Rain"),@"drop.fill",@"RSRoyalRain"],@[rs_tr(@"Fondo",@"Background"),@"photo.fill",@"RSRoyalBackground"]];
        for(NSArray *choice in choices) {
            NSString *key=choice[2]; BOOL on=rs_enabled(key,YES);
            UIView *tile=[UIView new];rs_glass(tile,on?accent:rs_hex(0x526174),12);
            UISwitch *toggle=[UISwitch new];toggle.on=on;toggle.onTintColor=accent;toggle.accessibilityLabel=choice[0];toggle.transform=CGAffineTransformMakeScale(.60,.60);
            __weak UIView *weakTile=tile;
            [toggle addAction:[UIAction actionWithHandler:^(UIAction *sender){
                BOOL enabled=((UISwitch *)sender.sender).on;rs_set_effect(key,enabled);
                weakTile.layer.borderColor=[rs_ice_edge(enabled?accent:rs_hex(0x526174)) colorWithAlphaComponent:.78].CGColor;
                if([key isEqualToString:@"RSRoyalBackground"])refresh(); else rs_attach_atmosphere(weakSelf.navigationController.view);
            }] forControlEvents:UIControlEventValueChanged];
            UILabel *label=rs_label(choice[0],11,UIFontWeightSemibold);
            UIImageView *symbol=[[UIImageView alloc] initWithImage:[UIImage systemImageNamed:choice[1]]];symbol.tintColor=[key isEqualToString:@"RSRoyalLightning"]?rs_hex(0xC48AFF):([key isEqualToString:@"RSRoyalRain"]?rs_hex(0x54F8E9):([key isEqualToString:@"RSRoyalBackground"]?rs_gold():rs_hex(0xA3EFFF)));symbol.contentMode=UIViewContentModeScaleAspectFit;
            UIStackView *heading=rs_stack(@[symbol,label],NO,4);heading.alignment=UIStackViewAlignmentCenter;[symbol.widthAnchor constraintEqualToConstant:14].active=YES;[symbol.heightAnchor constraintEqualToConstant:15].active=YES;
            UIStackView *inner=rs_stack(@[heading,toggle],YES,0);inner.alignment=UIStackViewAlignmentCenter;inner.translatesAutoresizingMaskIntoConstraints=NO;[tile addSubview:inner];
            [NSLayoutConstraint activateConstraints:@[[inner.centerXAnchor constraintEqualToAnchor:tile.centerXAnchor],[inner.centerYAnchor constraintEqualToAnchor:tile.centerYAnchor]]];[effects addObject:tile];
        }
        UIStackView *fx=rs_stack(effects,NO,5);fx.distribution=UIStackViewDistributionFillEqually;[fx.heightAnchor constraintEqualToConstant:58].active=YES;[appearanceItems addObject:fx];
    }
    [items addObject:rs_panel(appearanceItems,accent)];
    UIStackView *links=rs_stack(@[
        rs_social(@"TikTok",@"music.note",@"https://www.tiktok.com/@randy_zt?_r=1&_t=ZP-9CJYoRa7oTf",rs_hex(0x70EFFF)),
        rs_social(@"Instagram",@"camera.fill",@"https://www.instagram.com/rs_92.15?lqvp=MXM5dTFwcTZrbHNueQ%3D%3D&utm_source=qr",rs_hex(0xFF83C2)),
        rs_social(@"Discord",@"bubble.left.and.bubble.right.fill",@"https://discord.gg/SKCSUEyqD",rs_hex(0xB6B2FF)),
        rs_social(@"WhatsApp",@"phone.bubble.left.fill",@"https://chat.whatsapp.com/I9cqOEkPxs1K5VWt5bG8cd?s=cl&p=i&iam=2",rs_hex(0x51F29B)),
        rs_social(@"Telegram",@"paperplane.fill",@"https://t.me/Randy_zt1",rs_hex(0x57D9FF))
    ],NO,4);links.distribution=UIStackViewDistributionFillEqually;[links.heightAnchor constraintEqualToConstant:56].active=YES;
    UILabel *networks=rs_label(rs_tr(@"Redes oficiales",@"Official networks"),15,UIFontWeightBold);
    [items addObject:rs_panel(@[networks,links],accent)];

    UIView *header=[[UIView alloc] initWithFrame:CGRectMake(0,0,MAX(self.tableView.bounds.size.width,320),740)];
    UIStackView *stack=rs_stack(items,YES,9);stack.translatesAutoresizingMaskIntoConstraints=NO;[header addSubview:stack];
    [NSLayoutConstraint activateConstraints:@[
        [stack.topAnchor constraintEqualToAnchor:header.topAnchor constant:2],
        [stack.leadingAnchor constraintEqualToAnchor:header.leadingAnchor constant:14],
        [stack.trailingAnchor constraintEqualToAnchor:header.trailingAnchor constant:-14]
    ]];
    // Exact fitted vertical size; header height is not guessed.
    CGFloat width=MAX(self.tableView.bounds.size.width,320);
    CGSize size=[stack systemLayoutSizeFittingSize:CGSizeMake(width-28,UILayoutFittingCompressedSize.height) withHorizontalFittingPriority:UILayoutPriorityRequired verticalFittingPriority:UILayoutPriorityFittingSizeLevel];
    header.frame=CGRectMake(0,0,width,ceil(size.height)+13);
    _rsHeaderSignature=[[self rs_homeSignature] copy];
    // Remote news is fetched without changing the fitted header size.
    return header;
}

// Check the signed session deadline on resume and while the app remains open.
// A valid session is always checked against the existing server on resume.
- (void)rs_showLoginIfRequired {
    if(!rs_license_verified)(void)rs_restore_cached_license();
    if(rs_license_active()||rs_license_busy||UIApplication.sharedApplication.applicationState!=UIApplicationStateActive)return;
    UINavigationController *nav=self.navigationController;UIViewController *top=nav.topViewController;
    if(!nav.view.window||!top||nav.presentedViewController||top.presentedViewController)return;
    RSRoyalLoginController *login=[RSRoyalLoginController new];[top presentViewController:login animated:NO completion:nil];
}
- (void)rs_sessionForeground:(NSNotification *)note {
    (void)note;
    UINavigationController *nav=self.navigationController;
    if(!nav.view.window||nav.presentedViewController||nav.topViewController.presentedViewController)return;
    if(!rs_license_active()){[self rs_showLoginIfRequired];return;}
    if(NSDate.date.timeIntervalSince1970-rs_last_session_check<300)return;
    __weak typeof(self) weakSelf=self;
    rs_license_request(nil,^{typeof(self) me=weakSelf;if(!me)return;[me rs_showLoginIfRequired];if(rs_license_active()&&me.navigationController.topViewController==me)me.tableView.tableHeaderView=[me homeHeader];});
}
- (void)rs_startSessionWatch {
    if(_rsSessionTimer)return;
    BOOL restored=rs_restore_cached_license();
    [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(rs_sessionForeground:) name:UIApplicationDidBecomeActiveNotification object:nil];
    __weak typeof(self) weakSelf=self;
    _rsSessionTimer=[NSTimer scheduledTimerWithTimeInterval:60 repeats:YES block:^(NSTimer *timer){typeof(self) me=weakSelf;if(!me){[timer invalidate];return;}[me rs_showLoginIfRequired];}];
    // Older R20 sessions are upgraded silently; do not cover the app with the
    // login while the signed 10-day session remains valid.
    if(restored&&!rs_secure_get(@"licenseExpiry").length)rs_license_request(nil,^{typeof(self) me=weakSelf;if(me&&me.navigationController.topViewController==me)me.tableView.tableHeaderView=[me homeHeader];});
}
- (void)dealloc {[_rsSessionTimer invalidate];[NSNotificationCenter.defaultCenter removeObserver:self name:UIApplicationDidBecomeActiveNotification object:nil];}
// Persistent navigation belongs to the home screen, not the scrolling header.
- (void)rs_removeChrome
{
    [_rsBottomNav removeFromSuperview];_rsBottomNav=nil;
    [_rsStatusCover removeFromSuperview];_rsStatusCover=nil;
    [_rsAtmosphere removeFromSuperview];_rsAtmosphere=nil;
}
- (void)rs_openLicense
{
    [self.navigationController pushViewController:[RSRoyalLicenseController new] animated:YES];
}
- (void)rs_openDevice
{
    [self.navigationController pushViewController:rs_device_screen(wq_device_line()) animated:YES];
}
- (void)rs_openEditions
{
    __weak typeof(self) weakSelf=self;
    RSRoyalScreen *s=rs_editions_screen(^(NSString *edition){
        typeof(self) me=weakSelf;if(!me)return;
        [NSUserDefaults.standardUserDefaults setObject:edition forKey:@"RSRoyalEdition"];
        [me.navigationController pushViewController:[[RSRoyalCatalogController alloc] initWithEdition:edition] animated:YES];
    },^{[weakSelf rs_openLicense];},^{[weakSelf.navigationController pushViewController:[RSRoyalOrganizer new] animated:YES];});
    [self.navigationController pushViewController:s animated:YES];
}
- (void)rs_openProfile
{
    __weak typeof(self) weakSelf=self;UIColor *accent=dm_accent_color();
    RSRoyalScreen *profile=[[RSRoyalScreen alloc] initWithTitle:rs_tr(@"Perfil",@"Profile")];(void)profile.view;
    UILabel *heading=rs_imperial_title(@"RANDY MOD RS",24);UILabel *subtitle=rs_multiline(rs_tr(@"Cuenta y preferencias",@"Account and preferences"),13,rs_hex(0xA4CDE5));
    UIImageView *profileLogo=rs_logo_view(71);rs_cloud_art(@"brand",profileLogo,nil);UIStackView *identity=rs_stack(@[profileLogo,rs_stack(@[heading,subtitle],YES,6)],NO,12);identity.alignment=UIStackViewAlignmentCenter;
    [profile.body addArrangedSubview:rs_login_glass(@[identity,rs_imperial_divider(),rs_owner_badge()])];
    UILabel *caption=rs_multiline(rs_tr(@"DÍAS RESTANTES",@"DAYS LEFT"),12,rs_hex(0x91D8FF));
    UILabel *days=rs_imperial_title(rs_license_days(),52);days.textColor=rs_gold();
    UILabel *status=rs_multiline(rs_license_active()?rs_tr(@"Licencia activa",@"Active license"):rs_license_summary(),14,rs_hex(0x7AE9CA));
    UILabel *expiry=rs_imperial_expiry_label();expiry.text=rs_expiry_text();UILabel *renewal=rs_multiline(rs_next_login(),12,rs_hex(0x69E4FF));
    UIImageView *shield=[[UIImageView alloc]initWithImage:[UIImage systemImageNamed:@"checkmark.shield.fill" withConfiguration:[UIImageSymbolConfiguration configurationWithPointSize:52 weight:UIImageSymbolWeightLight]]];shield.tintColor=rs_gold();shield.contentMode=UIViewContentModeScaleAspectFit;[shield.widthAnchor constraintEqualToConstant:76].active=YES;
    UIStackView *licenseHeader=rs_stack(@[rs_stack(@[caption,days,status,expiry,renewal],YES,3),shield],NO,12);
    UIButton *details=rs_action(rs_tr(@"Ver licencia",@"View license"),rs_tr(@"Estado y vencimiento",@"Status and expiration"),@"key.fill",rs_gold(),^{[weakSelf rs_openLicense];});
    [profile.body addArrangedSubview:rs_login_glass(@[licenseHeader,rs_imperial_divider(),details])];
    [profile.body addArrangedSubview:rs_action(rs_tr(@"Canjear código o key",@"Redeem code or key"),rs_tr(@"Renovar licencia RS",@"Renew RS license"),@"ticket.fill",rs_gold(),^{[weakSelf rs_openLicense];})];
    [profile.body addArrangedSubview:rs_action(rs_tr(@"Idiomas",@"Languages"),wq_language_name(wq_chosen_language()),@"globe.americas.fill",accent,^{[weakSelf.navigationController pushViewController:[WQLanguageViewController new] animated:YES];})];
    [profile.body addArrangedSubview:rs_action(rs_tr(@"Versiones iOS",@"iOS version"),[NSString stringWithFormat:@"iOS %@",UIDevice.currentDevice.systemVersion],@"iphone",accent,^{[weakSelf rs_openDevice];})];
    BOOL backgroundOn=rs_enabled(@"RSRoyalBackground",YES);
    UIView *backgroundTile=[UIView new];rs_glass(backgroundTile,backgroundOn?accent:rs_hex(0x526174),15);
    UILabel *backgroundTitle=rs_label(rs_tr(@"Fondo Crystal",@"Crystal background"),14,UIFontWeightBold);
    UILabel *backgroundSub=rs_multiline(rs_tr(@"Activa o desactiva el fondo visual de la app",@"Turn the app background on or off"),11,rs_hex(0xA9CFE5));
    UISwitch *backgroundSwitch=[UISwitch new];backgroundSwitch.on=backgroundOn;backgroundSwitch.onTintColor=accent;
    [backgroundSwitch addAction:[UIAction actionWithHandler:^(UIAction *a){BOOL on=((UISwitch *)a.sender).on;rs_set_effect(@"RSRoyalBackground",on);profile.view.backgroundColor=rs_hex(0x040E1B);for(UIView *v in profile.view.subviews)if([v isKindOfClass:UIImageView.class])v.hidden=!on;} ] forControlEvents:UIControlEventValueChanged];
    UIStackView *backgroundCopy=rs_stack(@[backgroundTitle,backgroundSub],YES,3);UIStackView *backgroundRow=rs_stack(@[backgroundCopy,backgroundSwitch],NO,10);backgroundRow.alignment=UIStackViewAlignmentCenter;backgroundRow.translatesAutoresizingMaskIntoConstraints=NO;[backgroundTile addSubview:backgroundRow];
    [NSLayoutConstraint activateConstraints:@[[backgroundRow.topAnchor constraintEqualToAnchor:backgroundTile.topAnchor constant:12],[backgroundRow.bottomAnchor constraintEqualToAnchor:backgroundTile.bottomAnchor constant:-12],[backgroundRow.leadingAnchor constraintEqualToAnchor:backgroundTile.leadingAnchor constant:14],[backgroundRow.trailingAnchor constraintEqualToAnchor:backgroundTile.trailingAnchor constant:-14]]];
    [profile.body addArrangedSubview:backgroundTile];
    // App settings are available only through the approved owner/web tools.
    // Do not open the legacy configuration browser from the profile.

    // No information popup in Perfil; original licenses and attribution remain
    // in the bundled upstream documentation and source repository.
    profile.onAppear=^{days.text=rs_license_days();status.text=rs_license_active()?rs_tr(@"Licencia activa",@"Active license"):rs_license_summary();expiry.text=rs_expiry_text();renewal.text=rs_next_login();};
    [self.navigationController pushViewController:profile animated:YES];
}
- (void)rs_installChrome
{
    [self rs_removeChrome];
    if(self.navigationController.topViewController!=self)return;
    UIView *host=self.navigationController.view;if(!host)return;
    UIColor *accent=dm_accent_color();__weak typeof(self) weakSelf=self;
    UILayoutGuide *safe=host.safeAreaLayoutGuide;
    UIView *bar=[UIView new];rs_glass(bar,accent,29);bar.translatesAutoresizingMaskIntoConstraints=NO;[host addSubview:bar];_rsBottomNav=bar;
    UIStackView *nav=rs_stack(@[
        rs_tab(rs_tr(@"Inicio",@"Home"),@"house",accent,YES,^{typeof(self) me=weakSelf;if(me)[me.tableView setContentOffset:CGPointMake(0,-me.tableView.adjustedContentInset.top) animated:YES];}),
        rs_tab(rs_tr(@"Parches",@"Patches"),@"square.stack.3d.up",accent,NO,^{[weakSelf rs_openEditions];} ),
        rs_tab(rs_tr(@"Perfil",@"Profile"),@"person",accent,NO,^{[weakSelf rs_openProfile];})
    ],NO,5);nav.distribution=UIStackViewDistributionFillEqually;nav.translatesAutoresizingMaskIntoConstraints=NO;[bar addSubview:nav];
    [NSLayoutConstraint activateConstraints:@[
        [bar.leadingAnchor constraintEqualToAnchor:safe.leadingAnchor constant:14],[bar.trailingAnchor constraintEqualToAnchor:safe.trailingAnchor constant:-14],
        [bar.bottomAnchor constraintEqualToAnchor:safe.bottomAnchor constant:-5],[bar.heightAnchor constraintEqualToConstant:63],
        [nav.topAnchor constraintEqualToAnchor:bar.topAnchor constant:4],[nav.bottomAnchor constraintEqualToAnchor:bar.bottomAnchor constant:-4],
        [nav.leadingAnchor constraintEqualToAnchor:bar.leadingAnchor constant:5],[nav.trailingAnchor constraintEqualToAnchor:bar.trailingAnchor constant:-5]
    ]];
    // Mask scrolling content from the system status-bar area without intercepting touches.
    UIVisualEffectView *cover=[[UIVisualEffectView alloc] initWithEffect:[UIBlurEffect effectWithStyle:UIBlurEffectStyleSystemUltraThinMaterialDark]];
    cover.backgroundColor=[rs_hex(0x061A2C) colorWithAlphaComponent:.10];
    cover.translatesAutoresizingMaskIntoConstraints=NO;cover.userInteractionEnabled=NO;cover.accessibilityElementsHidden=YES;[host addSubview:cover];_rsStatusCover=cover;
    [NSLayoutConstraint activateConstraints:@[[cover.topAnchor constraintEqualToAnchor:host.topAnchor],[cover.bottomAnchor constraintEqualToAnchor:safe.topAnchor],[cover.leadingAnchor constraintEqualToAnchor:host.leadingAnchor],[cover.trailingAnchor constraintEqualToAnchor:host.trailingAnchor]]];
    rs_attach_atmosphere(host);
    UIEdgeInsets inset=self.tableView.contentInset;inset.bottom=83;self.tableView.contentInset=inset;
    UIEdgeInsets indicator=self.tableView.verticalScrollIndicatorInsets;indicator.bottom=83;self.tableView.verticalScrollIndicatorInsets=indicator;
}

