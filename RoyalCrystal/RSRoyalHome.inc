- (UIView *)homeHeader
{
    __weak typeof(self) weakSelf = self;
    UIColor *accent=dm_accent_color();
    NSMutableArray<UIView *> *items=[NSMutableArray new];
    void (^refresh)(void)=^{
        typeof(self) me=weakSelf; if(!me)return;
        dm_apply_appearance(me.view.window);
        dm_style_table(me.tableView);
        me.tableView.tableHeaderView=[me homeHeader];
        [me.tableView reloadData];
    };

    if (_availableVersion.length) {
        UIButton *banner=rs_card(WQLocalizedFormat(@"WQ Files %@ is available",_availableVersion),@"Información de versión",@"arrow.down.circle",rs_gold(),NO,^{
            [UIApplication.sharedApplication openURL:[NSURL URLWithString:@"https://github.com/kolbicz/WQFiles/releases/latest"] options:@{} completionHandler:nil];
        });
        [banner.heightAnchor constraintEqualToConstant:56].active=YES;[items addObject:banner];
    }
    UIView *hero=rs_hero(wq_device_line(),accent,^{
        [weakSelf.navigationController pushViewController:[WQClassicSettingsViewController new] animated:YES];
    },^{[weakSelf openRow:@"notes"];});
    [hero.heightAnchor constraintEqualToConstant:256].active=YES; [items addObject:hero];

    UIButton *patch=rs_card(@"Parches",@"Abrir catálogo",@"square.stack.3d.up.fill",accent,YES,^{[weakSelf openRow:@"patches"];});
    [patch.heightAnchor constraintEqualToConstant:76].active=YES; [items addObject:patch];

    UIButton *license=rs_card(@"Mi licencia",@"Sin conexión",@"key.fill",rs_gold(),NO,^{
        UIAlertController *alert=[UIAlertController alertControllerWithTitle:@"Mi licencia" message:@"El servicio de licencias aún no está configurado en esta versión. No se ha validado ninguna key." preferredStyle:UIAlertControllerStyleAlert];
        [alert addAction:[UIAlertAction actionWithTitle:@"Cerrar" style:UIAlertActionStyleCancel handler:nil]];
        [weakSelf presentViewController:alert animated:YES completion:nil];
    });
    UIButton *versions=rs_card(@"Versiones iOS",@"Ver dispositivo",@"iphone",accent,NO,^{
        NSString *minimum=NSBundle.mainBundle.infoDictionary[@"MinimumOSVersion"]?:@"No disponible";
        NSString *message=[NSString stringWithFormat:@"%@\n\nVersión mínima declarada: iOS %@. La compatibilidad de cada función debe verificarse en el dispositivo.",wq_device_line(),minimum];
        UIAlertController *alert=[UIAlertController alertControllerWithTitle:@"Información iOS" message:message preferredStyle:UIAlertControllerStyleAlert];
        [alert addAction:[UIAlertAction actionWithTitle:@"Cerrar" style:UIAlertActionStyleCancel handler:nil]];
        [weakSelf presentViewController:alert animated:YES completion:nil];
    });
    UIStackView *info=rs_stack(@[license,versions],NO,8); info.distribution=UIStackViewDistributionFillEqually; [info.heightAnchor constraintEqualToConstant:69].active=YES; [items addObject:info];

    UIButtonConfiguration *acfg=[UIButtonConfiguration plainButtonConfiguration];
    acfg.title=@"Apariencia"; acfg.image=[UIImage systemImageNamed:@"paintpalette"]; acfg.imagePadding=7; acfg.baseForegroundColor=UIColor.whiteColor;
    UIButton *appearance=[UIButton buttonWithConfiguration:acfg primaryAction:[UIAction actionWithHandler:^(UIAction *__unused a){
        BOOL expanded=rs_enabled(@"RSRoyalAppearanceExpanded",YES);
        rs_set_effect(@"RSRoyalAppearanceExpanded",!expanded);refresh();
    }]];
    appearance.contentHorizontalAlignment=UIControlContentHorizontalAlignmentLeading;
    [appearance.heightAnchor constraintEqualToConstant:32].active=YES;
    NSMutableArray<UIView *> *appearanceItems=[NSMutableArray arrayWithObject:appearance];
    if (rs_enabled(@"RSRoyalAppearanceExpanded",YES)) {
        NSMutableArray<UIButton *> *swatches=[NSMutableArray new];
        for (NSNumber *index in @[@0,@3,@5,@4,@1,@6]) {
            NSUInteger i=index.unsignedIntegerValue; UIColor *color=dm_accent_colors()[i];
            UIButton *sw=[UIButton buttonWithType:UIButtonTypeCustom]; sw.backgroundColor=color; sw.layer.cornerRadius=10; sw.layer.borderColor=UIColor.whiteColor.CGColor; sw.layer.borderWidth=dm_accent_index()==i?2:0.5;
            if(dm_accent_index()==i)[sw setImage:[UIImage systemImageNamed:@"checkmark.circle.fill"] forState:UIControlStateNormal];
            sw.tintColor=UIColor.whiteColor; sw.accessibilityLabel=@[@"Azul eléctrico",@"Violeta",@"Rosa",@"Dorado",@"Esmeralda",@"Azul hielo",@"Rubí",@"Grafito"][i];
            [sw addAction:[UIAction actionWithHandler:^(UIAction *__unused a){dm_set_accent_index(i);refresh();}] forControlEvents:UIControlEventTouchUpInside];
            [swatches addObject:sw];
        }
        UIStackView *strip=rs_stack(swatches,NO,7);strip.distribution=UIStackViewDistributionFillEqually;[strip.heightAnchor constraintEqualToConstant:42].active=YES;[appearanceItems addObject:strip];

        NSMutableArray<UIButton *> *effects=[NSMutableArray new];
        NSArray *choices=@[@[@"Nieve",@"snowflake",@"RSRoyalSnow"],@[@"Rayos",@"bolt.fill",@"RSRoyalLightning"],@[@"Lluvia",@"drop.fill",@"RSRoyalRain"]];
        for(NSArray *choice in choices) {
            NSString *key=choice[2];BOOL on=rs_enabled(key,![key isEqualToString:@"RSRoyalLightning"]);
            UIButton *effect=rs_card(choice[0],on?@"Activado":@"Desactivado",choice[1],on?accent:rs_hex(0x475569),NO,^{rs_set_effect(key,!on);refresh();});
            [effects addObject:effect];
        }
        UIStackView *fx=rs_stack(effects,NO,5);fx.distribution=UIStackViewDistributionFillEqually;[fx.heightAnchor constraintEqualToConstant:50].active=YES;[appearanceItems addObject:fx];
    }
    [items addObject:rs_panel(appearanceItems,accent)];
    UIStackView *links=rs_stack(@[
        rs_social(@"TikTok",@"music.note",@"https://www.tiktok.com/@randy_zt?_r=1&_t=ZP-9CJYoRa7oTf",rs_hex(0x70EFFF)),
        rs_social(@"Instagram",@"camera.fill",@"https://www.instagram.com/rs_92.15?lqvp=MXM5dTFwcTZrbHNueQ%3D%3D&utm_source=qr",rs_hex(0xFF83C2)),
        rs_social(@"Discord",@"bubble.left.and.bubble.right.fill",@"https://discord.gg/SKCSUEyqD",rs_hex(0xB6B2FF)),
        rs_social(@"WhatsApp",@"phone.bubble.left.fill",@"https://chat.whatsapp.com/I9cqOEkPxs1K5VWt5bG8cd?s=cl&p=i&iam=2",rs_hex(0x51F29B)),
        rs_social(@"Telegram",@"paperplane.fill",@"https://t.me/Randy_zt1",rs_hex(0x57D9FF))
    ],NO,4);links.distribution=UIStackViewDistributionFillEqually;[links.heightAnchor constraintEqualToConstant:57].active=YES;
    UILabel *networks=rs_label(@"Redes oficiales",15,UIFontWeightBold);
    [items addObject:rs_panel(@[networks,links],accent)];

    UIButton *advanced=rs_card(_rsAdvancedVisible?@"Ocultar herramientas":@"Herramientas y ajustes",@"Funciones originales",@"slider.horizontal.3",accent,NO,^{
        typeof(self) me=weakSelf;if(!me)return;me->_rsAdvancedVisible=!me->_rsAdvancedVisible;refresh();
    });
    [advanced.heightAnchor constraintEqualToConstant:55].active=YES;[items addObject:advanced];
    UIView *header=[[UIView alloc] initWithFrame:CGRectMake(0,0,MAX(self.tableView.bounds.size.width,320),740)];
    UIStackView *stack=rs_stack(items,YES,10);stack.translatesAutoresizingMaskIntoConstraints=NO;[header addSubview:stack];
    [NSLayoutConstraint activateConstraints:@[
        [stack.topAnchor constraintEqualToAnchor:header.topAnchor constant:8],
        [stack.leadingAnchor constraintEqualToAnchor:header.leadingAnchor constant:14],
        [stack.trailingAnchor constraintEqualToAnchor:header.trailingAnchor constant:-14],
        [stack.bottomAnchor constraintEqualToAnchor:header.bottomAnchor constant:-12]
    ]];
    // Exact fitted vertical size; header height is not guessed.
    CGFloat width=MAX(self.tableView.bounds.size.width,320);
    CGSize size=[stack systemLayoutSizeFittingSize:CGSizeMake(width-28,UILayoutFittingCompressedSize.height) withHorizontalFittingPriority:UILayoutPriorityRequired verticalFittingPriority:UILayoutPriorityFittingSizeLevel];
    header.frame=CGRectMake(0,0,width,ceil(size.height)+20);
    return header;
}

