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
        [me rs_installChrome];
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
    [hero.heightAnchor constraintEqualToConstant:276].active=YES; [items addObject:hero];

    UIButton *patch=rs_card(@"Parches",@"Abrir catálogo",@"square.stack.3d.up.fill",accent,YES,^{[weakSelf openRow:@"patches"];});
    [patch.heightAnchor constraintEqualToConstant:78].active=YES; [items addObject:patch];

    UIButton *license=rs_card(@"Mi licencia",@"Ver estado",@"key.fill",rs_gold(),NO,^{
        UIAlertController *alert=[UIAlertController alertControllerWithTitle:@"Mi licencia" message:@"El servicio de licencias aún no está configurado en esta versión. No se ha validado ninguna key." preferredStyle:UIAlertControllerStyleAlert];
        [alert addAction:[UIAlertAction actionWithTitle:@"Cerrar" style:UIAlertActionStyleCancel handler:nil]];
        [weakSelf presentViewController:alert animated:YES completion:nil];
    });
    UIButton *versions=rs_card(@"Versiones iOS",@"Ver compatibilidad",@"iphone",accent,NO,^{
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
            UIButton *sw=[UIButton buttonWithType:UIButtonTypeCustom]; sw.backgroundColor=color; [sw setBackgroundImage:rs_crystal_surface(color,YES,(NSInteger)i+5) forState:UIControlStateNormal]; sw.clipsToBounds=YES; sw.layer.cornerRadius=10; sw.layer.borderColor=UIColor.whiteColor.CGColor; sw.layer.borderWidth=dm_accent_index()==i?2:0.5;
            if(dm_accent_index()==i)[sw setImage:[UIImage systemImageNamed:@"checkmark.circle.fill"] forState:UIControlStateNormal];
            sw.tintColor=UIColor.whiteColor; sw.accessibilityLabel=@[@"Azul eléctrico",@"Violeta",@"Rosa",@"Dorado",@"Esmeralda",@"Azul hielo",@"Rubí",@"Grafito"][i];
            [sw addAction:[UIAction actionWithHandler:^(UIAction *__unused a){dm_set_accent_index(i);refresh();}] forControlEvents:UIControlEventTouchUpInside];
            [swatches addObject:sw];
        }
        UIStackView *strip=rs_stack(swatches,NO,7);strip.distribution=UIStackViewDistributionFillEqually;[strip.heightAnchor constraintEqualToConstant:46].active=YES;[appearanceItems addObject:strip];

        NSMutableArray<UIView *> *effects=[NSMutableArray new];
        NSArray *choices=@[@[@"Nieve",@"snowflake",@"RSRoyalSnow"],@[@"Rayos",@"bolt.fill",@"RSRoyalLightning"],@[@"Lluvia",@"drop.fill",@"RSRoyalRain"]];
        for(NSArray *choice in choices) {
            NSString *key=choice[2]; BOOL on=rs_enabled(key,![key isEqualToString:@"RSRoyalLightning"]);
            UIView *tile=[UIView new];rs_glass(tile,on?accent:rs_hex(0x526174),13);
            UISwitch *toggle=[UISwitch new];toggle.on=on;toggle.onTintColor=accent;toggle.accessibilityLabel=choice[0];toggle.transform=CGAffineTransformMakeScale(.74,.74);
            [toggle addAction:[UIAction actionWithHandler:^(UIAction *sender){rs_set_effect(key,((UISwitch *)sender.sender).on);refresh();}] forControlEvents:UIControlEventValueChanged];
            UILabel *label=rs_label(choice[0],12,UIFontWeightSemibold);
            UIImageView *symbol=[[UIImageView alloc] initWithImage:[UIImage systemImageNamed:choice[1]]];symbol.tintColor=on?accent:UIColor.whiteColor;symbol.contentMode=UIViewContentModeScaleAspectFit;
            UIStackView *heading=rs_stack(@[symbol,label],NO,4);heading.alignment=UIStackViewAlignmentCenter;[symbol.widthAnchor constraintEqualToConstant:14].active=YES;[symbol.heightAnchor constraintEqualToConstant:15].active=YES;
            UIStackView *inner=rs_stack(@[heading,toggle],YES,1);inner.alignment=UIStackViewAlignmentCenter;inner.translatesAutoresizingMaskIntoConstraints=NO;[tile addSubview:inner];
            [NSLayoutConstraint activateConstraints:@[[inner.centerXAnchor constraintEqualToAnchor:tile.centerXAnchor],[inner.centerYAnchor constraintEqualToAnchor:tile.centerYAnchor]]];[effects addObject:tile];
        }
        UIStackView *fx=rs_stack(effects,NO,5);fx.distribution=UIStackViewDistributionFillEqually;[fx.heightAnchor constraintEqualToConstant:61].active=YES;[appearanceItems addObject:fx];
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

    UIView *header=[[UIView alloc] initWithFrame:CGRectMake(0,0,MAX(self.tableView.bounds.size.width,320),740)];
    UIStackView *stack=rs_stack(items,YES,11);stack.translatesAutoresizingMaskIntoConstraints=NO;[header addSubview:stack];
    [NSLayoutConstraint activateConstraints:@[
        [stack.topAnchor constraintEqualToAnchor:header.topAnchor constant:2],
        [stack.leadingAnchor constraintEqualToAnchor:header.leadingAnchor constant:14],
        [stack.trailingAnchor constraintEqualToAnchor:header.trailingAnchor constant:-14]
    ]];
    // Exact fitted vertical size; header height is not guessed.
    CGFloat width=MAX(self.tableView.bounds.size.width,320);
    CGSize size=[stack systemLayoutSizeFittingSize:CGSizeMake(width-28,UILayoutFittingCompressedSize.height) withHorizontalFittingPriority:UILayoutPriorityRequired verticalFittingPriority:UILayoutPriorityFittingSizeLevel];
    header.frame=CGRectMake(0,0,width,ceil(size.height)+13);
    return header;
}

// Persistent navigation belongs to the home screen, not the scrolling header.
- (void)rs_removeChrome
{
    [_rsBottomNav removeFromSuperview];_rsBottomNav=nil;
    [_rsStatusCover removeFromSuperview];_rsStatusCover=nil;
    [_rsAtmosphere removeFromSuperview];_rsAtmosphere=nil;
}
- (void)rs_openProfile
{
    __weak typeof(self) weakSelf=self;
    NSMutableArray *groups=[NSMutableArray arrayWithObject:@{@"title":@"Perfil",@"rows":@[
        wq_row(@"rslicense",@"Mi licencia",@"key.fill",rs_gold()),
        wq_row(@"rssettings",@"Ajustes",@"gearshape.fill",dm_accent_color())
    ]}];
    [groups addObjectsFromArray:_browse?:@[]];
    RSRoyalToolsController *profile=[[RSRoyalToolsController alloc] initWithSections:groups onSelection:^(NSString *rid){
        typeof(self) me=weakSelf;if(!me)return;
        if([rid isEqualToString:@"rssettings"]){
            [me.navigationController pushViewController:[WQClassicSettingsViewController new] animated:YES];
        }else if([rid isEqualToString:@"rslicense"]){
            UIAlertController *a=[UIAlertController alertControllerWithTitle:@"Mi licencia" message:@"Servicio de licencias todavía no conectado." preferredStyle:UIAlertControllerStyleAlert];
            [a addAction:[UIAlertAction actionWithTitle:@"Cerrar" style:UIAlertActionStyleCancel handler:nil]];[me.navigationController.topViewController presentViewController:a animated:YES completion:nil];
        }else{[me openRow:rid];}
    }];
    profile.tableView.tableFooterView=[self authorFooter];
    [self.navigationController pushViewController:profile animated:YES];
}
- (void)rs_installChrome
{
    [self rs_removeChrome];
    if(self.navigationController.topViewController!=self)return;
    UIView *host=self.navigationController.view;if(!host)return;
    UIColor *accent=dm_accent_color();__weak typeof(self) weakSelf=self;
    RSRoyalAtmosphere *atmosphere=[RSRoyalAtmosphere new]; atmosphere.translatesAutoresizingMaskIntoConstraints=NO;
    [host addSubview:atmosphere];_rsAtmosphere=atmosphere;
    UILayoutGuide *safe=host.safeAreaLayoutGuide;
    [NSLayoutConstraint activateConstraints:@[[atmosphere.topAnchor constraintEqualToAnchor:safe.topAnchor],[atmosphere.bottomAnchor constraintEqualToAnchor:safe.bottomAnchor],[atmosphere.leadingAnchor constraintEqualToAnchor:host.leadingAnchor],[atmosphere.trailingAnchor constraintEqualToAnchor:host.trailingAnchor]]];
    UIView *bar=[UIView new];rs_glass(bar,accent,29);bar.translatesAutoresizingMaskIntoConstraints=NO;[host addSubview:bar];_rsBottomNav=bar;
    UIStackView *nav=rs_stack(@[
        rs_tab(@"Inicio",@"house.fill",accent,YES,^{typeof(self) me=weakSelf;if(me)[me.tableView setContentOffset:CGPointMake(0,-me.tableView.adjustedContentInset.top) animated:YES];}),
        rs_tab(@"Parches",@"square.stack.3d.up",accent,NO,^{[weakSelf openRow:@"patches"];} ),
        rs_tab(@"Perfil",@"person.crop.circle",accent,NO,^{[weakSelf rs_openProfile];})
    ],NO,5);nav.distribution=UIStackViewDistributionFillEqually;nav.translatesAutoresizingMaskIntoConstraints=NO;[bar addSubview:nav];
    [NSLayoutConstraint activateConstraints:@[
        [bar.leadingAnchor constraintEqualToAnchor:safe.leadingAnchor constant:14],[bar.trailingAnchor constraintEqualToAnchor:safe.trailingAnchor constant:-14],
        [bar.bottomAnchor constraintEqualToAnchor:safe.bottomAnchor constant:-5],[bar.heightAnchor constraintEqualToConstant:65],
        [nav.topAnchor constraintEqualToAnchor:bar.topAnchor constant:4],[nav.bottomAnchor constraintEqualToAnchor:bar.bottomAnchor constant:-4],
        [nav.leadingAnchor constraintEqualToAnchor:bar.leadingAnchor constant:5],[nav.trailingAnchor constraintEqualToAnchor:bar.trailingAnchor constant:-5]
    ]];
    // Mask scrolling content from the system status-bar area without intercepting touches.
    UIVisualEffectView *cover=[[UIVisualEffectView alloc] initWithEffect:[UIBlurEffect effectWithStyle:UIBlurEffectStyleSystemChromeMaterialDark]];
    cover.translatesAutoresizingMaskIntoConstraints=NO;cover.userInteractionEnabled=NO;cover.accessibilityElementsHidden=YES;[host addSubview:cover];_rsStatusCover=cover;
    [NSLayoutConstraint activateConstraints:@[[cover.topAnchor constraintEqualToAnchor:host.topAnchor],[cover.bottomAnchor constraintEqualToAnchor:safe.topAnchor],[cover.leadingAnchor constraintEqualToAnchor:host.leadingAnchor],[cover.trailingAnchor constraintEqualToAnchor:host.trailingAnchor]]];
    UIEdgeInsets inset=self.tableView.contentInset;inset.bottom=77;self.tableView.contentInset=inset;
    UIEdgeInsets indicator=self.tableView.verticalScrollIndicatorInsets;indicator.bottom=77;self.tableView.verticalScrollIndicatorInsets=indicator;
}
