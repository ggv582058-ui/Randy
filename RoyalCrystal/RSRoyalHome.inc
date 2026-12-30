- (NSString *)rs_homeSignature {
    NSString *signature=[NSString stringWithFormat:@"%@/%lu/%ld/%d/%d/%d/%d/%@/%@/%@",wq_chosen_language()?:@"",(unsigned long)dm_accent_index(),(long)dm_theme(),dm_glass_enabled(),dm_colored_icons(),rs_enabled(@"RSRoyalAppearanceExpanded",YES),rs_enabled(@"RSRoyalExtraColors",NO),[rs_license_summary() stringByAppendingString:rs_mod_state()],_availableVersion?:@"",UIDevice.currentDevice.systemVersion];
    return [signature stringByAppendingFormat:@"/%@/%@",rs40_username(),rs_license_role?:@""];
}
- (UIView *)homeHeader
{
    rs_weather_defaults();
    __weak typeof(self) weakSelf = self;
    UIColor *accent=dm_accent_color();rs38_apply_accent(accent);
    NSMutableArray<UIView *> *items=[NSMutableArray new];
    void (^refresh)(void)=^{
        typeof(self) me=weakSelf; if(!me)return;
        dm_apply_appearance(me.view.window);
        dm_style_table(me.tableView);
        me.tableView.tableHeaderView=[me homeHeader];
        [me.tableView reloadData];
        [me rs_installChrome];
        rs_attach_atmosphere(me.navigationController.view);
    };

    UIView *hero=rs_hero(wq_device_line(),accent,^{
        [weakSelf rs_openProfile];
    },^{rs_open_news(weakSelf);});
    UIButton *announcement=rs_card(rs_tr(@"Novedades RS",@"RS News"),rs_tr(@"Abre Novedades",@"Open News"),@"megaphone.fill",accent,YES,^{rs_open_news(weakSelf);});
    NSLayoutConstraint *announcementHeight=[announcement.heightAnchor constraintEqualToConstant:60];announcementHeight.priority=999;announcementHeight.active=YES;[items addObject:announcement];
    [items addObject:hero];
    if(rs42_exclusive_access()){
        UIButton *membership=rs_card(rs_tr(@"MI ESPACIO EXCLUSIVO",@"MY EXCLUSIVE SPACE"),[NSString stringWithFormat:@"%@ · %@",rs40_username(),rs40_role_title()],@"crown.fill",rs_gold(),YES,^{[weakSelf rs_openProfile];});
        [membership.heightAnchor constraintEqualToConstant:76].active=YES;[items addObject:membership];
    }
    if(rs_is_owner())[items addObject:rs_owner_badge()];
    UILabel *modState=rs_label(rs_mod_state(),13,UIFontWeightHeavy);modState.textAlignment=NSTextAlignmentCenter;modState.textColor=rs_mod_active()?rs_hex(0x60F4BD):rs_hex(0xA4CDE5);[items addObject:rs_panel(@[modState],accent)];

    UIButton *patch=rs_card(rs_tr(@"Parches",@"Patches"),rs_tr(@"Elegir edición",@"Choose your edition"),@"square.stack.3d.up.fill",accent,YES,^{[weakSelf rs_openEditions];});
    [patch.heightAnchor constraintEqualToConstant:78].active=YES; [items addObject:patch];

    UIButton *license=rs_card(rs_tr(@"Mi licencia",@"My license"),rs_license_active()?rs_license_summary():rs_tr(@"Ver estado",@"View status"),@"key.fill",accent,NO,^{[weakSelf rs_openLicense];});
    UIButton *versions=rs_card(rs_tr(@"Versiones iOS",@"iOS version"),[NSString stringWithFormat:@"iOS %@",UIDevice.currentDevice.systemVersion],@"iphone",accent,NO,^{[weakSelf rs_openDevice];});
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
        NSArray *paletteOrder=@[@0,@3,@5,@4,@1,@6,@2,@7,@8,@9,@10,@11];
        NSMutableArray<UIButton *> *swatches=[NSMutableArray new];
        for (NSNumber *index in [paletteOrder subarrayWithRange:NSMakeRange(0,more?12:6)]) {
            NSUInteger i=index.unsignedIntegerValue; UIColor *color=dm_accent_colors()[i];
            UIButton *sw=[UIButton buttonWithType:UIButtonTypeCustom]; sw.backgroundColor=color; [sw setBackgroundImage:rs_crystal_surface(color,YES,(NSInteger)i+5) forState:UIControlStateNormal]; sw.clipsToBounds=YES; sw.layer.cornerRadius=10; sw.layer.borderColor=UIColor.whiteColor.CGColor; sw.layer.borderWidth=dm_accent_index()==i?2:0.5;
            if(dm_accent_index()==i)[sw setImage:[UIImage systemImageNamed:@"checkmark.circle.fill"] forState:UIControlStateNormal];
            sw.tintColor=UIColor.whiteColor; sw.accessibilityLabel=rs40_shared(@[@"Azul eléctrico",@"Violeta",@"Rosa",@"Dorado",@"Esmeralda",@"Azul hielo",@"Rubí",@"Grafito",@"Ámbar solar",@"Violeta hielo",@"Coral",@"Menta polar"][i]);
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
        NSArray *choices=@[@[rs_tr(@"Nieve",@"Snow"),@"snowflake",@"RSRoyalSnow"],@[rs_tr(@"Rayos",@"Lightning"),@"bolt.fill",@"RSRoyalLightning"],@[rs_tr(@"Lluvia",@"Rain"),@"drop.fill",@"RSRoyalRain"],@[rs_tr(@"Niebla",@"Mist"),@"cloud.fog.fill",@"RSRoyalFog"]];
        for(NSArray *choice in choices) {
            NSString *key=choice[2]; BOOL on=rs_enabled(key,YES);
            UIView *tile=[UIView new];rs_glass(tile,on?accent:rs_hex(0x526174),12);
            UISwitch *toggle=[UISwitch new];toggle.on=on;toggle.onTintColor=accent;toggle.accessibilityLabel=choice[0];toggle.transform=CGAffineTransformMakeScale(.74,.74);
            __weak UIView *weakTile=tile;
            [toggle addAction:[UIAction actionWithHandler:^(UIAction *sender){
                BOOL enabled=((UISwitch *)sender.sender).on;rs_set_effect(key,enabled);
                weakTile.layer.borderColor=[rs38_metal(dm_accent_color()) colorWithAlphaComponent:enabled?.98:.58].CGColor;
                rs_attach_atmosphere(weakSelf.navigationController.view);
            }] forControlEvents:UIControlEventValueChanged];
            UILabel *label=rs_label(choice[0],11,UIFontWeightSemibold);
            UIImageView *symbol=[[UIImageView alloc] initWithImage:[UIImage systemImageNamed:choice[1]]];symbol.tintColor=[key isEqualToString:@"RSRoyalLightning"]?rs_hex(0x41C9FF):([key isEqualToString:@"RSRoyalRain"]?rs_hex(0x54D9FF):rs_hex(0xA3EFFF));symbol.contentMode=UIViewContentModeScaleAspectFit;
            UIStackView *heading=rs_stack(@[symbol,label],NO,4);heading.alignment=UIStackViewAlignmentCenter;[symbol.widthAnchor constraintEqualToConstant:14].active=YES;[symbol.heightAnchor constraintEqualToConstant:15].active=YES;
            UIStackView *inner=rs_stack(@[heading,toggle],YES,0);inner.alignment=UIStackViewAlignmentCenter;inner.translatesAutoresizingMaskIntoConstraints=NO;[tile addSubview:inner];
            [NSLayoutConstraint activateConstraints:@[[inner.centerXAnchor constraintEqualToAnchor:tile.centerXAnchor],[inner.centerYAnchor constraintEqualToAnchor:tile.centerYAnchor]]];[effects addObject:tile];
        }
        for(NSUInteger row=0;row<2;row++){UIStackView *fx=rs_stack([effects subarrayWithRange:NSMakeRange(row*2,2)],NO,7);fx.distribution=UIStackViewDistributionFillEqually;[fx.heightAnchor constraintEqualToConstant:55].active=YES;[appearanceItems addObject:fx];}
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
    __weak UIView *weakHeader=header;__weak UIStackView *weakStack=stack;__weak UIButton *weakAnnouncement=announcement;
    rs_cloud_json(@"/v1/royal-announcement?summary=1",NO,^(NSDictionary *r){
        typeof(self) me=weakSelf;UIView *h=weakHeader;UIStackView *st=weakStack;UIButton *button=weakAnnouncement;
        NSDictionary *notice=[r[@"announcement"] isKindOfClass:NSDictionary.class]?r[@"announcement"]:nil;
        if(!h||!st||!button||me.tableView.tableHeaderView!=h)return;
        NSString *headline=[notice[@"title"] isKindOfClass:NSString.class]?notice[@"title"]:nil;
        UIButtonConfiguration *cfg=button.configuration;
        cfg.subtitle=headline.length?headline:(r?rs_tr(@"Sin comunicados publicados",@"No announcements published"):rs_tr(@"No se pudieron cargar los anuncios",@"Unable to load announcements"));
        button.configuration=cfg;
        CGFloat w=CGRectGetWidth(h.bounds);CGSize fit=[st systemLayoutSizeFittingSize:CGSizeMake(w-28,UILayoutFittingCompressedSize.height) withHorizontalFittingPriority:UILayoutPriorityRequired verticalFittingPriority:UILayoutPriorityFittingSizeLevel];
        h.frame=CGRectMake(0,0,w,ceil(fit.height)+13);me.tableView.tableHeaderView=h;
    });
    return header;
}

// Check the signed session deadline on resume and while the app remains open.
// A valid session is always checked against the existing server on resume.
- (void)rs_showLoginIfRequired {
    if(rs_license_active()||rs_license_busy||UIApplication.sharedApplication.applicationState!=UIApplicationStateActive)return;
    UINavigationController *nav=self.navigationController;UIViewController *top=nav.topViewController;
    if(!nav.view.window||!top||nav.presentedViewController||top.presentedViewController)return;
    RSRoyalLoginController *login=[RSRoyalLoginController new];[top presentViewController:login animated:NO completion:nil];
}
- (void)rs_sessionForeground:(NSNotification *)note {
    (void)note;
    UINavigationController *nav=self.navigationController;
    if(!nav.view.window||nav.presentedViewController||nav.topViewController.presentedViewController)return;
    __weak typeof(self) weakSelf=self;
    rs_license_request(nil,^{typeof(self) me=weakSelf;if(!me)return;[me rs_showLoginIfRequired];if(rs_license_active()&&me.navigationController.topViewController==me&&![[me rs_homeSignature]isEqualToString:me->_rsHeaderSignature])me.tableView.tableHeaderView=[me homeHeader];});
}
- (void)rs_startSessionWatch {
    if(_rsSessionTimer)return;
    [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(rs_sessionForeground:) name:UIApplicationDidBecomeActiveNotification object:nil];
    __weak typeof(self) weakSelf=self;
    _rsSessionTimer=[NSTimer scheduledTimerWithTimeInterval:30 repeats:YES block:^(NSTimer *timer){typeof(self) me=weakSelf;if(!me){[timer invalidate];return;}[me rs_showLoginIfRequired];}];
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
- (void)rs_openProfile {
    __weak typeof(self) weakSelf=self;UIColor *accent=dm_accent_color();
    RSRoyalScreen *profile=[[RSRoyalScreen alloc]initWithTitle:rs_tr(@"Perfil",@"Profile")];(void)profile.view;
    [profile.body addArrangedSubview:rs_reference_header(rs_tr(@"Perfil",@"Profile"))];
    UIImageView *logo=rs_logo_view(rs42_exclusive_access()?96:84);UIImage *avatar=[UIImage imageWithContentsOfFile:rs41_avatar_path()];if(avatar){logo.image=avatar;logo.contentMode=UIViewContentModeScaleAspectFill;logo.clipsToBounds=YES;}else logo.image=[UIImage imageNamed:@"RSRoyalIconSource.jpg"];
    UILabel *name=rs_imperial_title(rs40_username(),23);
    UIImageView *verified=rs37_icon(@"checkmark.seal.fill",20,rs_hex(0x35CFFF));verified.hidden=!rs_license_active();verified.isAccessibilityElement=YES;verified.accessibilityLabel=rs_tr(@"Licencia verificada por RS",@"License verified by RS");
    __weak RSRoyalScreen *weakProfile=profile;
    UIButton *editName=rs_action(rs_tr(@"Personalizar nombre",@"Customize name"),rs_tr(@"Elige el nombre que quieras mostrar",@"Choose the name you want to display"),@"pencil",accent,^{rs40_edit_username(weakProfile,^{name.text=rs40_username();});});
    UIButton *photo=rs_action(rs_tr(@"Elegir foto",@"Choose photo"),rs_tr(@"Cuenta y preferencias",@"Account and preferences"),@"camera.fill",accent,^{rs41_choose_avatar(weakProfile,logo);});
    RSRoyalMember43 *membership=rs43_membership_card(logo,name,verified,rs_license_active()?rs_license_role:@"member",@[rs_stack(@[editName,photo],YES,11)]);
    [profile.body addArrangedSubview:membership];
    BOOL vip=rs_license_active()&&[rs_license_role isEqualToString:@"vip"];
    BOOL admin=rs_license_active()&&([rs_license_role isEqualToString:@"admin"]||rs_is_owner());
    BOOL basic=rs_license_active()&&!vip&&!admin;
    UIStackView *categories=rs_stack(@[rs42_key_tier(@"member",basic),rs42_key_tier(@"vip",vip),rs42_key_tier(@"admin",admin)],NO,8);categories.distribution=UIStackViewDistributionFillEqually;[profile.body addArrangedSubview:categories];
    NSString *stored=rs_license_active()?rs_secure_get(@"currentKey"):nil;
    NSString *masked=stored.length?[NSString stringWithFormat:@"•••• •••• %@",[stored substringFromIndex:MAX((NSInteger)0,(NSInteger)stored.length-4)]]:rs_tr(@"Disponible al volver a iniciar sesión",@"Available after signing in again");
    [profile.body addArrangedSubview:rs_action(rs_tr(@"Copiar mi key",@"Copy my key"),masked,@"doc.on.doc",accent,^{rs40_copy_key(weakProfile);})];
    UILabel *days=rs_imperial_title(rs40_days_title(),40);
    UILabel *status=rs_multiline(rs_license_active()?rs_tr(@"✓ Licencia activa",@"✓ Active license"):rs_license_summary(),13,rs_hex(0x63F4B5));
    UILabel *expiry=rs_imperial_expiry_label();expiry.text=rs_expiry_text();UILabel *renewal=rs_multiline(rs_next_login(),12,rs_hex(0x9DDCF5));
    [profile.body addArrangedSubview:rs37_license_panel(days,status,expiry,renewal,rs_tr(@"ESTADO DE LICENCIA",@"LICENSE STATUS"))];
    if(rs_license_active())[profile.body addArrangedSubview:rs_clock_panel(YES)];
    [profile.body addArrangedSubview:rs37_section(rs_tr(@"INFORMACIÓN DEL DISPOSITIVO",@"DEVICE INFORMATION"),@"cpu")];
    NSString *model=[[wq_device_line() componentsSeparatedByString:@" ("]firstObject]?:UIDevice.currentDevice.model;
    NSString *identifier=rs_installation_id()?:@"—";identifier=identifier.length>8?[[identifier substringToIndex:8]stringByAppendingString:@"••••••••"]:identifier;
    [profile.body addArrangedSubview:rs37_device_panel(model,UIDevice.currentDevice.systemVersion,identifier,@"RS MOD · R44")];
    UIButton *details=rs_action(rs_tr(@"Ver licencia",@"View license"),rs_tr(@"Estado y vencimiento",@"Status and expiration"),@"key.fill",accent,^{[weakSelf rs_openLicense];});
    UIButton *redeem=rs_action(rs_tr(@"Canjear key",@"Redeem key"),rs_tr(@"Renovar licencia RS",@"Renew RS license"),@"qrcode",accent,^{[weakSelf rs_openLicense];});
    UIStackView *actions=rs_stack(@[details,redeem],NO,9);actions.distribution=UIStackViewDistributionFillEqually;[profile.body addArrangedSubview:actions];
    [profile.body addArrangedSubview:rs_action(rs_tr(@"Idiomas / Languages",@"Languages / Idiomas"),wq_language_name(wq_chosen_language()),@"globe.americas.fill",accent,^{[weakSelf.navigationController pushViewController:[WQLanguageViewController new] animated:YES];})];
    [profile.body addArrangedSubview:rs_action(rs_tr(@"Información iOS",@"iOS information"),[@"iOS " stringByAppendingString:UIDevice.currentDevice.systemVersion],@"iphone",accent,^{[weakSelf rs_openDevice];})];
    [profile.body addArrangedSubview:rs_action(rs_tr(@"Configuración",@"Settings"),rs_tr(@"Preferencias",@"Preferences"),@"gearshape",accent,^{[weakSelf.navigationController pushViewController:[WQClassicSettingsViewController new] animated:YES];})];
    void (^updateProfile)(void)=^{membership.rankCode=rs_license_active()?rs_license_role:@"member";name.text=rs40_username();verified.hidden=!rs_license_active();days.text=rs40_days_title();status.text=rs_license_active()?rs_tr(@"✓ Licencia activa",@"✓ Active license"):rs_license_summary();expiry.text=rs_expiry_text();renewal.text=rs_next_login();
        for(UIView *tile in [categories.arrangedSubviews copy]){[categories removeArrangedSubview:tile];[tile removeFromSuperview];}
        BOOL currentVip=rs_license_active()&&[rs_license_role isEqualToString:@"vip"],currentAdmin=rs_license_active()&&([rs_license_role isEqualToString:@"admin"]||rs_is_owner()),currentBasic=rs_license_active()&&!currentVip&&!currentAdmin;
        for(UIView *tile in @[rs42_key_tier(@"member",currentBasic),rs42_key_tier(@"vip",currentVip),rs42_key_tier(@"admin",currentAdmin)])[categories addArrangedSubview:tile];
    };
    profile.onAppear=^{updateProfile();rs_license_request(nil,updateProfile);};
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
    // Match the status safe area to the same quiet viewport color. No blurred
    // wallpaper crop is placed across the top of the screen.
    UIView *cover=[UIView new];cover.backgroundColor=rs_hex(0x020D1B);cover.translatesAutoresizingMaskIntoConstraints=NO;cover.userInteractionEnabled=NO;[host addSubview:cover];_rsStatusCover=cover;
    [NSLayoutConstraint activateConstraints:@[[cover.topAnchor constraintEqualToAnchor:host.topAnchor],[cover.bottomAnchor constraintEqualToAnchor:safe.topAnchor],[cover.leadingAnchor constraintEqualToAnchor:host.leadingAnchor],[cover.trailingAnchor constraintEqualToAnchor:host.trailingAnchor]]];
    UINavigationBarAppearance *appearance=[UINavigationBarAppearance new];[appearance configureWithTransparentBackground];appearance.backgroundColor=UIColor.clearColor;appearance.backgroundEffect=nil;appearance.shadowColor=UIColor.clearColor;
    self.navigationController.navigationBar.standardAppearance=appearance;self.navigationController.navigationBar.scrollEdgeAppearance=appearance;self.navigationController.navigationBar.tintColor=rs_gold();
    rs_attach_atmosphere(host);
    UIEdgeInsets inset=self.tableView.contentInset;inset.bottom=83;self.tableView.contentInset=inset;
    UIEdgeInsets indicator=self.tableView.verticalScrollIndicatorInsets;indicator.bottom=83;self.tableView.verticalScrollIndicatorInsets=indicator;
}

