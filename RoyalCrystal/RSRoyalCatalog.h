/* Presentation-only collection membership. Does not change original payloads,
   bundle identifiers, application targets, authorizations, or patch operations. */
static NSString *const rs_collection_pref=@"RSRoyalCollectionMembershipV1";
static NSString *rs_collection_id(WQPatchItem *item){
    return item.packageID.length?item.packageID:nil;
}
static NSString *rs_collection_for(WQPatchItem *item){
    NSString *key=rs_collection_id(item);
    NSDictionary *map=[NSUserDefaults.standardUserDefaults dictionaryForKey:rs_collection_pref];
    id value=key?map[key]:nil;
    return [value isEqual:@"FREE FIRE"]||[value isEqual:@"FREE FIRE MAX"]?value:@"";
}
static void rs_collection_set(WQPatchItem *item, NSString *edition){
    NSString *key=rs_collection_id(item);if(!key.length)return;
    NSMutableDictionary *map=[[NSUserDefaults.standardUserDefaults dictionaryForKey:rs_collection_pref] mutableCopy]?:[NSMutableDictionary new];
    if([edition isEqualToString:@"FREE FIRE"]||[edition isEqualToString:@"FREE FIRE MAX"])map[key]=edition;
    else [map removeObjectForKey:key];
    [NSUserDefaults.standardUserDefaults setObject:map forKey:rs_collection_pref];
}
// Local display notes, independent of package data and activation.
static NSString *const rs_note_pref=@"RSRoyalPatchNoteV1";
static NSString *rs_note_get(NSString *key){
    id note=key.length?[NSUserDefaults.standardUserDefaults dictionaryForKey:rs_note_pref][key]:nil;
    return [note isKindOfClass:NSString.class]?note:@"";
}
static void rs_note_set(NSString *key,NSString *note){
    if(!key.length)return;
    NSString *value=[note stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceAndNewlineCharacterSet]?:@"";
    if(value.length>160){
        NSRange limit=[value rangeOfComposedCharacterSequencesForRange:NSMakeRange(0,160)];
        value=[value substringWithRange:limit];
    }
    NSMutableDictionary *map=[[NSUserDefaults.standardUserDefaults dictionaryForKey:rs_note_pref] mutableCopy]?:[NSMutableDictionary new];
    if(value.length)map[key]=value;else [map removeObjectForKey:key];
    [NSUserDefaults.standardUserDefaults setObject:map forKey:rs_note_pref];
}
// The image is purely local presentation metadata, separate from patch files.
#import <PhotosUI/PhotosUI.h>
#import <ImageIO/ImageIO.h>
static NSString *const rs_photo_pref=@"RSRoyalPatchPhotoV1";
static NSCache<NSString *,UIImage *> *rs_photo_cache(void){
    static NSCache<NSString *,UIImage *> *cache; static dispatch_once_t once;
    dispatch_once(&once,^{cache=[NSCache new];cache.totalCostLimit=8*1024*1024;cache.countLimit=40;});return cache;
}
static NSString *rs_photo_root(void){
    NSURL *support=[NSFileManager.defaultManager URLsForDirectory:NSApplicationSupportDirectory inDomains:NSUserDomainMask].firstObject;
    if(!support)return nil;NSURL *folder=[support URLByAppendingPathComponent:@"RSRoyalThumbnails" isDirectory:YES];
    if(![NSFileManager.defaultManager createDirectoryAtURL:folder withIntermediateDirectories:YES attributes:nil error:NULL])return nil;
    return folder.path;
}
static NSString *rs_photo_path(NSString *file){
    if(!file.length||![file.lastPathComponent isEqualToString:file]||![file.pathExtension isEqualToString:@"jpg"])return nil;
    return [rs_photo_root() stringByAppendingPathComponent:file];
}
static UIImage *rs_photo_get(NSString *key){
    if(!key.length)return nil;UIImage *cached=[rs_photo_cache() objectForKey:key];if(cached)return cached;
    NSString *file=[NSUserDefaults.standardUserDefaults dictionaryForKey:rs_photo_pref][key];
    NSString *path=rs_photo_path(file);UIImage *image=path?[UIImage imageWithContentsOfFile:path]:nil;
    if(image)[rs_photo_cache() setObject:image forKey:key cost:(NSUInteger)(image.size.width*image.size.height*4)];
    return image;
}
static BOOL rs_photo_set(NSString *key, NSData *jpeg){
    if(!key.length)return NO;
    NSMutableDictionary *map=[[NSUserDefaults.standardUserDefaults dictionaryForKey:rs_photo_pref] mutableCopy]?:[NSMutableDictionary new];
    NSString *file=map[key];NSString *path=rs_photo_path(file);
    if(!jpeg){
        if(path)[NSFileManager.defaultManager removeItemAtPath:path error:NULL];
        [map removeObjectForKey:key];[rs_photo_cache() removeObjectForKey:key];
    }else{
        if(!path){file=[NSUUID.UUID.UUIDString stringByAppendingPathExtension:@"jpg"];path=rs_photo_path(file);}
        if(!path||![jpeg writeToFile:path options:NSDataWritingAtomic error:NULL])return NO;
        map[key]=file;[rs_photo_cache() removeObjectForKey:key];
    }
    [NSUserDefaults.standardUserDefaults setObject:map forKey:rs_photo_pref];return YES;
}
static NSData *rs_photo_thumbnail(NSURL *url){
    if(!url)return nil;
    CGImageSourceRef source=CGImageSourceCreateWithURL((__bridge CFURLRef)url,NULL);if(!source)return nil;
    NSDictionary *options=@{(__bridge NSString *)kCGImageSourceCreateThumbnailFromImageAlways:@YES,(__bridge NSString *)kCGImageSourceCreateThumbnailWithTransform:@YES,(__bridge NSString *)kCGImageSourceThumbnailMaxPixelSize:@256,(__bridge NSString *)kCGImageSourceShouldCacheImmediately:@YES};
    CGImageRef thumb=CGImageSourceCreateThumbnailAtIndex(source,0,(__bridge CFDictionaryRef)options);CFRelease(source);
    if(!thumb)return nil;UIImage *image=[UIImage imageWithCGImage:thumb];CGImageRelease(thumb);
    return UIImageJPEGRepresentation(image,.82);
}

@interface RSRoyalOrganizer : UITableViewController
@end
@implementation RSRoyalOrganizer {
    NSArray<WQPatchItem *> *_items;
}
- (instancetype)init {
    if((self=[super initWithStyle:UITableViewStyleInsetGrouped])){
        self.title=rs_tr(@"Organizar catálogos",@"Organize catalogs");self.navigationItem.largeTitleDisplayMode=UINavigationItemLargeTitleDisplayModeNever;
    }return self;
}
- (void)viewDidLoad{
    [super viewDidLoad];dm_style_table(self.tableView);self.tableView.rowHeight=76;
}
- (void)viewWillAppear:(BOOL)animated{
    [super viewWillAppear:animated];
    _items=[[WQPatchManager sharedManager] allPatches];[self.tableView reloadData];
}
- (NSInteger)numberOfSectionsInTableView:(UITableView *__unused)table{return 3;}
- (NSArray<WQPatchItem *> *)itemsInSection:(NSInteger)section {
    NSString *edition=section==0?@"":(section==1?@"FREE FIRE":@"FREE FIRE MAX");
    NSMutableArray *result=[NSMutableArray new];for(WQPatchItem *item in _items)if([rs_collection_for(item) isEqualToString:edition])[result addObject:item];
    return result;
}
- (NSInteger)tableView:(UITableView *__unused)table numberOfRowsInSection:(NSInteger)section{
    return (NSInteger)[self itemsInSection:section].count;
}
- (NSString *)tableView:(UITableView *__unused)table titleForHeaderInSection:(NSInteger)section{
    NSString *name=section==0?rs_tr(@"Sin asignar",@"Unassigned"):(section==1?@"FREE FIRE":@"FREE FIRE MAX");
    return [NSString stringWithFormat:@"%@ · %lu",name,(unsigned long)[self itemsInSection:section].count];
}
- (NSString *)tableView:(UITableView *__unused)table titleForFooterInSection:(NSInteger)section {
    return section==0?rs_tr(@"Toca un archivo para asignarlo. No se modifica su contenido ni su destino.",@"Tap a file to assign it. Its contents and target are not changed."):nil;
}
- (UITableViewCell *)tableView:(UITableView *__unused)table cellForRowAtIndexPath:(NSIndexPath *)indexPath{
    UITableViewCell *cell=[[UITableViewCell alloc] initWithStyle:UITableViewCellStyleSubtitle reuseIdentifier:nil];
    WQPatchItem *item=[self itemsInSection:indexPath.section][(NSUInteger)indexPath.row];
    UIListContentConfiguration *content=[UIListContentConfiguration subtitleCellConfiguration];
    content.text=item.name;content.textProperties.font=[UIFont systemFontOfSize:17 weight:UIFontWeightSemibold];
    content.secondaryText=rs_collection_for(item).length?rs_collection_for(item):rs_tr(@"Elegir edición",@"Choose edition");
    content.image=[UIImage systemImageNamed:@"folder.fill"];content.imageProperties.tintColor=dm_accent_color();cell.contentConfiguration=content;
    cell.accessoryType=UITableViewCellAccessoryDisclosureIndicator;dm_style_cell(cell);return cell;
}
- (void)tableView:(UITableView *)table didSelectRowAtIndexPath:(NSIndexPath *)indexPath {
    [table deselectRowAtIndexPath:indexPath animated:YES];
    NSArray *items=[self itemsInSection:indexPath.section];if((NSUInteger)indexPath.row>=items.count)return;
    WQPatchItem *item=items[(NSUInteger)indexPath.row];
    if(!rs_collection_id(item).length)return;
    UIAlertController *sheet=[UIAlertController alertControllerWithTitle:item.name message:rs_tr(@"Selecciona solo la edición a la que pertenece el archivo.",@"Select the edition this file belongs to.") preferredStyle:UIAlertControllerStyleActionSheet];
    __weak typeof(self) weakSelf=self;
    for(NSString *edition in @[@"FREE FIRE",@"FREE FIRE MAX",@""]){
        NSString *label=edition.length?edition:rs_tr(@"Sin asignar",@"Unassigned");
        [sheet addAction:[UIAlertAction actionWithTitle:label style:UIAlertActionStyleDefault handler:^(UIAlertAction *__unused action){
            rs_collection_set(item,edition);[weakSelf.tableView reloadData];
        }]];
    }
    [sheet addAction:[UIAlertAction actionWithTitle:rs_tr(@"Cancelar",@"Cancel") style:UIAlertActionStyleCancel handler:nil]];
    sheet.popoverPresentationController.sourceView=table;
    sheet.popoverPresentationController.sourceRect=[table rectForRowAtIndexPath:indexPath];
    [self presentViewController:sheet animated:YES completion:nil];
}
@end

/* Subclass only the existing catalog screen: the original implementation's
   import, creation, edit, export and activation operations are unchanged. */
@interface RSRoyalCatalogController : WQPatchesViewController <PHPickerViewControllerDelegate>
- (instancetype)initWithEdition:(NSString *)edition;
@end
@implementation RSRoyalCatalogController {
    NSString *_edition;
    NSSet<NSString *> *_importBaseline;
    NSTimeInterval _importDeadline;
    UILabel *_summary;
    NSString *_photoItemID;
    UIView *_catalogBar;
    NSDictionary<NSString *,NSDictionary *> *_rsCloudByName;
    NSDictionary<NSString *,NSDictionary *> *_rsCloudByID;
    UIStackView *_rsServerPatches;
    NSTimeInterval _rsCloudFetchedAt;
    UIEdgeInsets _oldCatalogInset;
    UIEdgeInsets _oldCatalogIndicatorInset;
}
- (instancetype)initWithEdition:(NSString *)edition{
    if((self=[super init])){_edition=[edition copy];}
    return self;
}
- (void)viewDidLoad {
    [super viewDidLoad];self.title=_edition;
    self.navigationItem.largeTitleDisplayMode=UINavigationItemLargeTitleDisplayModeNever;
    // Kept as visual indicators by request. These two controls must not
    // open import or settings actions from the edition catalog.
    __weak typeof(self) weakSelf=self;
    UIBarButtonItem *plus=[[UIBarButtonItem alloc] initWithImage:[UIImage systemImageNamed:@"plus"] style:UIBarButtonItemStylePlain target:nil action:NULL];
    UIBarButtonItem *organize=[[UIBarButtonItem alloc] initWithImage:[UIImage systemImageNamed:@"folder.badge.gearshape"] style:UIBarButtonItemStylePlain target:nil action:NULL];
    plus.enabled=NO;organize.enabled=NO;
    plus.accessibilityLabel=rs_tr(@"Agregar deshabilitado",@"Add disabled");
    organize.accessibilityLabel=rs_tr(@"Herramientas deshabilitadas",@"Tools disabled");
    self.navigationItem.rightBarButtonItems=@[plus,organize];
    UIColor *tone=[_edition isEqualToString:@"FREE FIRE MAX"]?rs_gold():dm_accent_color();
    UIImageView *logo=rs_logo_view(60);logo.layer.borderColor=tone.CGColor;rs_cloud_art([_edition isEqual:@"FREE FIRE MAX"]?@"max":@"normal",logo,nil);
    UILabel *heading=rs_label(_edition,21,UIFontWeightHeavy);heading.textColor=UIColor.whiteColor;
    _summary=rs_multiline(@"",12,rs_hex(0xC2E6F5));
    UIStackView *head=rs_stack(@[logo,rs_stack(@[heading,_summary],YES,5)],NO,12);head.alignment=UIStackViewAlignmentCenter;
    UIButton *button=rs_card(rs_tr(@"Organizar archivos",@"Organize files"),rs_tr(@"Asignar a Normal o MAX",@"Assign to Standard or MAX"),@"folder.fill",tone,NO,^{typeof(self) me=weakSelf;if(me)[me.navigationController pushViewController:[RSRoyalOrganizer new] animated:YES];});
    button.enabled=NO;
    button.accessibilityLabel=rs_tr(@"Organizar archivos deshabilitado",@"Organize files disabled");
    [button.heightAnchor constraintEqualToConstant:47].active=YES;
    UIButton *online=rs_card(rs_tr(@"Patch Studio · Online",@"Patch Studio · Online"),rs_tr(@"Parches oficiales, fotos y descripciones",@"Official patches, images and descriptions"),@"icloud.and.arrow.down",tone,NO,^{typeof(self) me=weakSelf;if(me)[me.navigationController pushViewController:[[RSRoyalRemoteCatalog alloc]initWithProfile:[me->_edition isEqualToString:@"FREE FIRE MAX"]?@"max":@"normal"] animated:YES];});
    online.enabled=NO;
    online.accessibilityLabel=rs_tr(@"Los parches del servidor se muestran abajo",@"Server patches are shown below");
    [online.heightAnchor constraintEqualToConstant:47].active=YES;
    _rsServerPatches=rs_stack(@[rs_multiline(rs_tr(@"Sincronizando Patch Studio…",@"Syncing Patch Studio…"),13,rs_hex(0xA7DFFF))],YES,10);
    UILabel *cloudTitle=rs_label(rs_tr(@"PARCHES DEL SERVIDOR",@"SERVER PATCHES"),15,UIFontWeightHeavy);
    cloudTitle.textColor=rs_hex(0x6ED6FF);
    UIView *panel=rs_panel(@[head,button,online,cloudTitle,_rsServerPatches],tone);
    UIView *header=[[UIView alloc] initWithFrame:CGRectMake(0,0,MAX(self.tableView.bounds.size.width,320),310)];
    panel.translatesAutoresizingMaskIntoConstraints=NO;[header addSubview:panel];
    [NSLayoutConstraint activateConstraints:@[[panel.leadingAnchor constraintEqualToAnchor:header.leadingAnchor constant:16],[panel.trailingAnchor constraintEqualToAnchor:header.trailingAnchor constant:-16],[panel.topAnchor constraintEqualToAnchor:header.topAnchor constant:8],[panel.bottomAnchor constraintEqualToAnchor:header.bottomAnchor constant:-7]]];
    self.tableView.tableHeaderView=header;
    [self rs_sizeServerHeader];
    [self reloadPatches];
    // Start the cloud lookup immediately instead of leaving the header stuck
    // on a waiting label until the next appearance callback.
    [self rs_refreshCloudMetadata];
}
- (void)rs_sizeServerHeader {
    UIView *header=self.tableView.tableHeaderView;
    if(!header||!header.subviews.count)return;
    UIView *content=header.subviews.firstObject;
    CGFloat width=MAX(self.tableView.bounds.size.width,320);
    CGSize fitted=[content systemLayoutSizeFittingSize:CGSizeMake(width-32,UILayoutFittingCompressedSize.height)
        withHorizontalFittingPriority:UILayoutPriorityRequired
        verticalFittingPriority:UILayoutPriorityFittingSizeLevel];
    CGFloat height=MAX(250,ceil(fitted.height)+15);
    if(fabs(header.frame.size.height-height)<1)return;
    CGRect frame=header.frame;frame.size.height=height;header.frame=frame;
    self.tableView.tableHeaderView=header;
}
- (UIView *)rs_serverPatchCard:(NSDictionary *)item {
    NSString *name=[item[@"name"] isKindOfClass:NSString.class]?item[@"name"]:@"RS";
    NSString *description=[item[@"description"] isKindOfClass:NSString.class]?item[@"description"]:@"";
    NSString *category=[item[@"category"] isKindOfClass:NSString.class]?item[@"category"]:@"";
    NSString *identifier=[item[@"id"] isKindOfClass:NSString.class]?item[@"id"]:@"";
    UIImageView *art=rs_logo_view(56);
    if([[NSUUID alloc]initWithUUIDString:identifier])rs_cloud_art(identifier,art,nil);
    UILabel *label=rs_multiline(name,16,UIColor.whiteColor);
    label.font=[UIFont systemFontOfSize:16 weight:UIFontWeightBold];
    UILabel *meta=rs_multiline(category,11,rs_hex(0x79D8FF));
    UILabel *details=rs_multiline(description.length?description:rs_tr(@"Publicado por RS",@"Published by RS"),12,rs_hex(0xC3DEED));
    details.numberOfLines=3;
    UIStackView *copy=rs_stack(@[label,meta,details],YES,4);
    UIStackView *heading=rs_stack(@[art,copy],NO,10);
    heading.alignment=UIStackViewAlignmentCenter;
    UILabel *message=rs_multiline(@"",12,rs_hex(0x97E1FF));message.hidden=YES;
    NSDictionary *known=[NSUserDefaults.standardUserDefaults dictionaryForKey:@"RSRemotePatchMapV1"]?:@{};
    NSString *packageID=[known[identifier] isKindOfClass:NSString.class]?known[identifier]:nil;
    WQPatchItem *installed=nil;
    for(WQPatchItem *candidate in [[WQPatchManager sharedManager] allPatches]){
        if(packageID.length&&[candidate.packageID isEqualToString:packageID]){installed=candidate;break;}
    }
    UISwitch *toggle=[[UISwitch alloc]init];
    toggle.onTintColor=rs_hex(0x33C5FF);
    toggle.on=installed.isApplied;
    toggle.enabled=installed!=nil;
    toggle.accessibilityLabel=rs_tr(@"Activar o restaurar parche del servidor",@"Activate or restore server patch");
    __weak typeof(self) weakSelf=self;
    __weak UISwitch *weakToggle=toggle;
    [toggle addAction:[UIAction actionWithHandler:^(UIAction *action){
        (void)action;
        typeof(self) me=weakSelf;UISwitch *switchView=weakToggle;
        if(!me||!switchView)return;
        NSDictionary *mapping=[NSUserDefaults.standardUserDefaults dictionaryForKey:@"RSRemotePatchMapV1"];
        NSString *currentID=[mapping[identifier] isKindOfClass:NSString.class]?mapping[identifier]:nil;
        WQPatchItem *patch=nil;
        for(WQPatchItem *entry in [[WQPatchManager sharedManager] allPatches])
            if(currentID.length&&[entry.packageID isEqualToString:currentID]){patch=entry;break;}
        if(!patch){switchView.on=NO;switchView.enabled=NO;return;}
        if(switchView.isOn&&patch.isPasswordProtected&&!patch.isUnlocked){
            [me promptPassword:^(NSString *pwd){
                if(pwd.length)[me applyToggle:YES patch:patch password:pwd sender:switchView];
                else [switchView setOn:NO animated:YES];
            }];
        }else [me applyToggle:switchView.isOn patch:patch password:nil sender:switchView];
    }] forControlEvents:UIControlEventValueChanged];
    NSString *switchText=installed?(installed.isApplied?rs_tr(@"✓ RS MOD ACTIVADO",@"✓ RS MOD ACTIVATED"):rs_tr(@"RS MOD DESACTIVADO",@"RS MOD DEACTIVATED")):rs_tr(@"Importa para activar",@"Import before activating");
    UILabel *switchTitle=rs_multiline(switchText,12,installed&&installed.isApplied?rs_hex(0x54D4FF):rs_hex(0xB9E9FF));
    switchTitle.font=[UIFont systemFontOfSize:12 weight:UIFontWeightBold];
    UIStackView *switchRow=rs_stack(@[switchTitle,toggle],NO,8);
    switchRow.alignment=UIStackViewAlignmentCenter;
    __weak UILabel *weakStatus=switchTitle;
    UIButton *save=rs_action(installed?rs_tr(@"Volver a importar",@"Import again"):rs_tr(@"Descargar e importar",@"Download and import"),
        [NSString stringWithFormat:@"%.2f MB",[item[@"byte_size"] doubleValue]/1048576],
        @"arrow.down.circle.fill",rs_hex(0x49C5FF),^{[weakSelf rs_downloadServerPatch:item message:message toggle:weakToggle status:weakStatus];});
    return rs_login_glass(@[heading,save,switchRow,message]);
}
- (void)rs_downloadServerPatch:(NSDictionary *)item message:(UILabel *)message toggle:(UISwitch *)toggle status:(UILabel *)status {
    NSString *token=rs_secure_get(@"session"),*identifier=item[@"id"],*sha=item[@"sha256"];
    if(!rs_license_active()||!token.length||![[NSUUID alloc]initWithUUIDString:identifier]||![sha isKindOfClass:NSString.class]||sha.length!=64)return;
    if([message.text isEqualToString:rs_tr(@"Descargando…",@"Downloading…")])return;
    message.text=rs_tr(@"Descargando…",@"Downloading…");message.hidden=NO;
    NSURL *url=[NSURL URLWithString:[NSString stringWithFormat:@"%@/v1/catalog/%@/download",rs_cloud_origin,identifier]];
    NSMutableURLRequest *req=[NSMutableURLRequest requestWithURL:url cachePolicy:NSURLRequestReloadIgnoringLocalCacheData timeoutInterval:60];
    [req setValue:[@"Bearer " stringByAppendingString:token] forHTTPHeaderField:@"Authorization"];
    __weak typeof(self) weakSelf=self;
    [[NSURLSession.sharedSession downloadTaskWithRequest:req completionHandler:^(NSURL *file,NSURLResponse *response,NSError *error){
        NSURL *saved=nil;
        if(!error&&[(NSHTTPURLResponse *)response statusCode]==200&&file){
            NSNumber *size=nil;[file getResourceValue:&size forKey:NSURLFileSizeKey error:nil];
            if(size.unsignedLongLongValue>0&&size.unsignedLongLongValue<=32*1024*1024){
                NSData *data=[NSData dataWithContentsOfURL:file options:NSDataReadingMappedIfSafe error:nil];
                if(data.length){
                    unsigned char digest[CC_SHA256_DIGEST_LENGTH];
                    CC_SHA256(data.bytes,(CC_LONG)data.length,digest);
                    NSMutableString *hex=[NSMutableString new];
                    for(int i=0;i<CC_SHA256_DIGEST_LENGTH;i++)[hex appendFormat:@"%02x",digest[i]];
                    if([hex isEqualToString:sha]){
                        NSURL *folder=[[[NSFileManager defaultManager] URLsForDirectory:NSCachesDirectory inDomains:NSUserDomainMask] firstObject];
                        folder=[folder URLByAppendingPathComponent:@"RSRemoteFiles" isDirectory:YES];
                        [[NSFileManager defaultManager] createDirectoryAtURL:folder withIntermediateDirectories:YES attributes:nil error:nil];
                        NSURL *dest=[folder URLByAppendingPathComponent:[identifier stringByAppendingPathExtension:@"3105"]];
                        if([data writeToURL:dest options:NSDataWritingAtomic error:nil])saved=dest;
                    }
                }
            }
        }
        dispatch_async(dispatch_get_main_queue(),^{
            typeof(self) me=weakSelf;
            if(!saved){
                message.text=rs_tr(@"Error de descarga o verificación.",@"Download or verification failed.");
                return;
            }
            if(!me||!me.isViewLoaded)return;
            // Import the verified .3105 into the native patch manager instead
            // of opening iOS Share Sheet, which leaves the file outside the app.
            NSError *importError=nil;
            WQPatchItem *imported=[[WQPatchManager sharedManager] importPatchFromURL:saved password:nil error:&importError];
            if(!imported){
                message.text=[NSString stringWithFormat:rs_tr(@"Error al importar: %@",@"Import failed: %@"),
                    importError.localizedDescription?:rs_tr(@"Paquete inválido",@"Invalid patch package")];
                return;
            }
            rs_collection_set(imported,[me->_edition isEqualToString:@"FREE FIRE MAX"]?@"FREE FIRE MAX":@"FREE FIRE");
            NSMutableDictionary *mapping=[[NSUserDefaults.standardUserDefaults dictionaryForKey:@"RSRemotePatchMapV1"] mutableCopy]?:[NSMutableDictionary new];
            mapping[identifier]=imported.packageID;
            [NSUserDefaults.standardUserDefaults setObject:mapping forKey:@"RSRemotePatchMapV1"];
            // Keep the visible server card and its switch in-place, rather
            // than requiring scrolling beyond the server section.
            toggle.enabled=YES;
            toggle.on=imported.isApplied;
            status.text=imported.isApplied?rs_tr(@"✓ RS MOD ACTIVADO",@"✓ RS MOD ACTIVATED"):rs_tr(@"RS MOD DESACTIVADO",@"RS MOD DEACTIVATED");
            status.textColor=imported.isApplied?rs_hex(0x54D4FF):rs_hex(0xB9E9FF);
            [me reloadPatches];
            message.text=rs_tr(@"✓ Importado. Usa el interruptor de esta misma tarjeta.",@"✓ Imported. Use the switch on this card.");
            message.hidden=NO;
        });
    }] resume];
}
- (void)viewDidAppear:(BOOL)animated{
    [super viewDidAppear:animated];if(_catalogBar||self.navigationController.topViewController!=self)return;
    UIView *host=self.navigationController.view;UILayoutGuide *safe=host.safeAreaLayoutGuide;
    UIView *bar=[UIView new];rs_glass(bar,[_edition isEqualToString:@"FREE FIRE MAX"]?rs_gold():dm_accent_color(),25);bar.translatesAutoresizingMaskIntoConstraints=NO;
    __weak typeof(self) weakSelf=self;
    UIStackView *nav=rs_stack(@[
        rs_tab(rs_tr(@"Inicio",@"Home"),@"house",dm_accent_color(),NO,^{[weakSelf.navigationController popToRootViewControllerAnimated:YES];}),
        rs_tab(rs_tr(@"Catálogos",@"Catalogs"),@"square.stack.3d.up",dm_accent_color(),YES,^{[weakSelf.navigationController popViewControllerAnimated:YES];})
    ],NO,5);nav.distribution=UIStackViewDistributionFillEqually;nav.translatesAutoresizingMaskIntoConstraints=NO;[bar addSubview:nav];[host addSubview:bar];_catalogBar=bar;
    [NSLayoutConstraint activateConstraints:@[[bar.leadingAnchor constraintEqualToAnchor:safe.leadingAnchor constant:16],[bar.trailingAnchor constraintEqualToAnchor:safe.trailingAnchor constant:-16],[bar.bottomAnchor constraintEqualToAnchor:safe.bottomAnchor constant:-5],[bar.heightAnchor constraintEqualToConstant:61],[nav.topAnchor constraintEqualToAnchor:bar.topAnchor constant:3],[nav.bottomAnchor constraintEqualToAnchor:bar.bottomAnchor constant:-3],[nav.leadingAnchor constraintEqualToAnchor:bar.leadingAnchor constant:4],[nav.trailingAnchor constraintEqualToAnchor:bar.trailingAnchor constant:-4]]];
    _oldCatalogInset=self.tableView.contentInset;_oldCatalogIndicatorInset=self.tableView.verticalScrollIndicatorInsets;
    UIEdgeInsets inset=_oldCatalogInset;inset.bottom+=73;self.tableView.contentInset=inset;inset=_oldCatalogIndicatorInset;inset.bottom+=73;self.tableView.verticalScrollIndicatorInsets=inset;
    rs_attach_atmosphere(host);
    [self rs_refreshCloudMetadata];
}
- (void)rs_refreshCloudMetadata {
    if(NSDate.date.timeIntervalSince1970-_rsCloudFetchedAt<120)return;
    _rsCloudFetchedAt=NSDate.date.timeIntervalSince1970;
    NSString *profile=[_edition isEqualToString:@"FREE FIRE MAX"]?@"max":@"normal";
    __weak typeof(self) weakSelf=self;
    rs_cloud_json([@"/v1/catalog?profile=" stringByAppendingString:profile],YES,^(NSDictionary *response){
        typeof(self) me=weakSelf;if(!me)return;
        NSArray *items=[response[@"items"] isKindOfClass:NSArray.class]?response[@"items"]:@[];
        NSMutableDictionary *byName=[NSMutableDictionary new];
        NSMutableDictionary *byID=[NSMutableDictionary new];
        for(NSDictionary *item in items){
            if(![item isKindOfClass:NSDictionary.class])continue;
            NSString *name=[item[@"name"] isKindOfClass:NSString.class]?item[@"name"]:nil;
            NSString *remoteID=[item[@"id"] isKindOfClass:NSString.class]?item[@"id"]:nil;
            if(remoteID.length){
                byID[remoteID]=item;
                if(name.length)byName[name.lowercaseString]=item;
            }
        }
        me->_rsCloudByName=[byName copy];
        me->_rsCloudByID=[byID copy];
        if(me->_rsServerPatches){
            for(UIView *view in [me->_rsServerPatches.arrangedSubviews copy]){
                [me->_rsServerPatches removeArrangedSubview:view];[view removeFromSuperview];
            }
            if(!response){
                UILabel *offline=rs_multiline(rs_tr(@"Patch Studio no respondió. Puedes seguir usando tus parches locales y reabrir el catálogo para reintentar.",@"Patch Studio did not respond. Local patches remain available; reopen the catalog to retry."),13,rs_hex(0xFFC688));
                [me->_rsServerPatches addArrangedSubview:rs_login_glass(@[offline])];
                me->_rsCloudFetchedAt=0;
            }else if(!items.count){
                [me->_rsServerPatches addArrangedSubview:rs_multiline(rs_tr(@"Aún no hay parches publicados para esta edición.",@"No patches published for this edition yet."),13,rs_hex(0xC0DBEB))];
            }else{
                NSUInteger displayCount=MIN(items.count,25);
                for(NSUInteger i=0;i<displayCount;i++){
                    id entry=items[i];
                    if([entry isKindOfClass:NSDictionary.class])[me->_rsServerPatches addArrangedSubview:[me rs_serverPatchCard:(NSDictionary *)entry]];
                }
                if(items.count>displayCount){
                    [me->_rsServerPatches addArrangedSubview:rs_multiline(rs_tr(@"Hay más parches publicados. Consulta la web para ver el resto.",@"More patches are available on the website."),12,rs_hex(0x99DFFF))];
                }
            }
            [me rs_sizeServerHeader];
        }
        if(me.isViewLoaded&&me.view.window)[me.tableView reloadData];
    });
}
- (void)viewWillDisappear:(BOOL)animated{
    [super viewWillDisappear:animated];
    if(_catalogBar){[_catalogBar removeFromSuperview];_catalogBar=nil;self.tableView.contentInset=_oldCatalogInset;self.tableView.verticalScrollIndicatorInsets=_oldCatalogIndicatorInset;}
}
- (CGFloat)tableView:(UITableView *)tableView heightForRowAtIndexPath:(NSIndexPath *)indexPath{
    if(!self.patches.count)return [super tableView:tableView heightForRowAtIndexPath:indexPath];
    return 166;
}
// Keep the file toggle, photo and personal-note controls intact. Suppress
// the inherited edit/export/delete sheet on row taps and long presses.
- (void)tableView:(UITableView *)tableView didSelectRowAtIndexPath:(NSIndexPath *)indexPath {
    [tableView deselectRowAtIndexPath:indexPath animated:NO];
}
- (void)rs_showPatchState:(BOOL)active name:(NSString *)name {
    UIView *host=self.navigationController.view?:self.view;UIView *old=[host viewWithTag:0x52535453];[old removeFromSuperview];
    UIColor *tone=active?rs_hex(0x39E6A0):rs_hex(0xA8C8DC);
    UIView *toast=[UIView new];toast.tag=0x52535453;rs_glass(toast,tone,18);toast.translatesAutoresizingMaskIntoConstraints=NO;toast.alpha=0;toast.transform=CGAffineTransformMakeTranslation(0,-10);[host addSubview:toast];
    UIImageView *icon=[[UIImageView alloc]initWithImage:[UIImage systemImageNamed:active?@"checkmark.seal.fill":@"power" withConfiguration:[UIImageSymbolConfiguration configurationWithPointSize:20 weight:UIImageSymbolWeightSemibold]]];icon.tintColor=tone;[icon.widthAnchor constraintEqualToConstant:27].active=YES;
    UILabel *title=rs_label(active?rs_tr(@"RS MOD ACTIVADO",@"RS MOD ACTIVATED"):rs_tr(@"RS MOD DESACTIVADO",@"RS MOD DEACTIVATED"),15,UIFontWeightHeavy);title.textColor=tone;
    UILabel *detail=rs_multiline(name.length?name:@"RS",11,rs_hex(0xD5EAF6));UIStackView *labels=rs_stack(@[title,detail],YES,1);
    UIStackView *row=rs_stack(@[icon,labels],NO,10);row.alignment=UIStackViewAlignmentCenter;row.translatesAutoresizingMaskIntoConstraints=NO;[toast addSubview:row];
    UILayoutGuide *safe=host.safeAreaLayoutGuide;
    [NSLayoutConstraint activateConstraints:@[[toast.topAnchor constraintEqualToAnchor:safe.topAnchor constant:8],[toast.centerXAnchor constraintEqualToAnchor:host.centerXAnchor],[toast.widthAnchor constraintLessThanOrEqualToAnchor:host.widthAnchor constant:-32],[toast.widthAnchor constraintGreaterThanOrEqualToConstant:245],[row.topAnchor constraintEqualToAnchor:toast.topAnchor constant:10],[row.bottomAnchor constraintEqualToAnchor:toast.bottomAnchor constant:-10],[row.leadingAnchor constraintEqualToAnchor:toast.leadingAnchor constant:15],[row.trailingAnchor constraintEqualToAnchor:toast.trailingAnchor constant:-15]]];
    [UIView animateWithDuration:.18 animations:^{toast.alpha=1;toast.transform=CGAffineTransformIdentity;} completion:^(__unused BOOL done){dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(1.65*NSEC_PER_SEC)),dispatch_get_main_queue(),^{[UIView animateWithDuration:.18 animations:^{toast.alpha=0;toast.transform=CGAffineTransformMakeTranslation(0,-8);} completion:^(__unused BOOL finished){[toast removeFromSuperview];}];});}];
}
- (void)applyToggle:(BOOL)active patch:(WQPatchItem *)patch password:(NSString *)pwd sender:(UISwitch *)sender {
    // File replacement can be expensive. Keep it off the main/UI thread so
    // the switch, scrolling and weather effects stay responsive.
    sender.enabled=NO;NSString *displayName=[patch.name copy]?:@"RS";
    dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED,0),^{
        NSError *error=nil;BOOL success=[[WQPatchManager sharedManager] setPatchActive:active packageID:patch.packageID password:pwd error:&error];
        dispatch_async(dispatch_get_main_queue(),^{sender.enabled=YES;
        if(!success){
            [sender setOn:!active animated:YES];
            UIAlertController *alert=[UIAlertController alertControllerWithTitle:active?rs_tr(@"No se pudo activar",@"Activation failed"):rs_tr(@"No se pudo restaurar",@"Restore failed")
                message:error.localizedDescription?:rs_tr(@"No se pudo completar la operación.",@"Unable to complete operation.")
                preferredStyle:UIAlertControllerStyleAlert];
            [alert addAction:[UIAlertAction actionWithTitle:@"OK" style:UIAlertActionStyleCancel handler:nil]];
            [self presentViewController:alert animated:YES completion:nil];
            return;
        }
        [sender setOn:active animated:YES];
        [self reloadPatches];
        [self rs_showPatchState:active name:displayName];
    });});
}

- (UIContextMenuConfiguration *)tableView:(UITableView *)tableView
contextMenuConfigurationForRowAtIndexPath:(NSIndexPath *)indexPath point:(CGPoint)point {
    (void)tableView;(void)indexPath;(void)point;
    return nil;
}
- (void)rs_editNote:(WQPatchItem *)item {
    NSString *key=rs_collection_id(item);if(!key.length)return;
    UIAlertController *alert=[UIAlertController alertControllerWithTitle:rs_tr(@"Texto de la tarjeta",@"Card text") message:rs_tr(@"Escribe una nota o descripción personal (hasta 160 caracteres).",@"Write a personal note or description (up to 160 characters).") preferredStyle:UIAlertControllerStyleAlert];
    [alert addTextFieldWithConfigurationHandler:^(UITextField *field){field.text=rs_note_get(key);field.placeholder=rs_tr(@"Escribe aquí…",@"Write here…");field.clearButtonMode=UITextFieldViewModeWhileEditing;}];
    __weak typeof(self) weakSelf=self;__weak UIAlertController *weakAlert=alert;
    [alert addAction:[UIAlertAction actionWithTitle:rs_tr(@"Cancelar",@"Cancel") style:UIAlertActionStyleCancel handler:nil]];
    if(rs_note_get(key).length)[alert addAction:[UIAlertAction actionWithTitle:rs_tr(@"Borrar texto",@"Remove text") style:UIAlertActionStyleDestructive handler:^(UIAlertAction *a){(void)a;rs_note_set(key,@"");[weakSelf.tableView reloadData];}]];
    [alert addAction:[UIAlertAction actionWithTitle:rs_tr(@"Guardar",@"Save") style:UIAlertActionStyleDefault handler:^(UIAlertAction *a){(void)a;rs_note_set(key,weakAlert.textFields.firstObject.text?:@"");[weakSelf.tableView reloadData];}]];
    [self presentViewController:alert animated:YES completion:nil];
}
- (void)rs_editPhoto:(WQPatchItem *)item anchor:(UIView *)anchor {
    NSString *key=rs_collection_id(item);if(!key.length)return;
    UIAlertController *menu=[UIAlertController alertControllerWithTitle:rs_tr(@"Foto del catálogo",@"Catalog photo") message:rs_tr(@"Solo cambia la imagen de esta tarjeta.",@"Only the card image is changed.") preferredStyle:UIAlertControllerStyleActionSheet];
    __weak typeof(self) weakSelf=self;
    [menu addAction:[UIAlertAction actionWithTitle:rs_tr(@"Elegir foto",@"Choose photo") style:UIAlertActionStyleDefault handler:^(UIAlertAction *a){(void)a;
        typeof(self) me=weakSelf;if(!me)return;me->_photoItemID=[key copy];
        PHPickerConfiguration *config=[PHPickerConfiguration new];config.selectionLimit=1;config.filter=[PHPickerFilter imagesFilter];
        PHPickerViewController *picker=[[PHPickerViewController alloc] initWithConfiguration:config];picker.delegate=me;[me presentViewController:picker animated:YES completion:nil];
    }]];
    if(rs_photo_get(key))[menu addAction:[UIAlertAction actionWithTitle:rs_tr(@"Quitar foto",@"Remove photo") style:UIAlertActionStyleDestructive handler:^(UIAlertAction *a){(void)a;rs_photo_set(key,nil);[weakSelf.tableView reloadData];}]];
    [menu addAction:[UIAlertAction actionWithTitle:rs_tr(@"Cancelar",@"Cancel") style:UIAlertActionStyleCancel handler:nil]];
    menu.popoverPresentationController.sourceView=anchor?:self.view;menu.popoverPresentationController.sourceRect=anchor?anchor.bounds:CGRectMake(CGRectGetMidX(self.view.bounds),CGRectGetMidY(self.view.bounds),1,1);
    [self presentViewController:menu animated:YES completion:nil];
}
- (void)picker:(PHPickerViewController *)picker didFinishPicking:(NSArray<PHPickerResult *> *)results {
    NSString *key=[_photoItemID copy];_photoItemID=nil;[picker dismissViewControllerAnimated:YES completion:nil];if(!results.count||!key.length)return;
    NSItemProvider *provider=results.firstObject.itemProvider;
    __weak typeof(self) weakSelf=self;
    [provider loadFileRepresentationForTypeIdentifier:@"public.image" completionHandler:^(NSURL *url,NSError *error){
        (void)error;NSData *jpeg=rs_photo_thumbnail(url);
        dispatch_async(dispatch_get_main_queue(),^{
            typeof(self) me=weakSelf;BOOL saved=jpeg&&rs_photo_set(key,jpeg);if(!me)return;
            if(saved){[me.tableView reloadData];return;}
            UIAlertController *alert=[UIAlertController alertControllerWithTitle:rs_tr(@"No se guardó la foto",@"Photo not saved") message:rs_tr(@"Selecciona otra imagen e inténtalo de nuevo.",@"Choose another image and try again.") preferredStyle:UIAlertControllerStyleAlert];
            [alert addAction:[UIAlertAction actionWithTitle:@"OK" style:UIAlertActionStyleCancel handler:nil]];if(!me.presentedViewController)[me presentViewController:alert animated:YES completion:nil];
        });
    }];
}
- (void)rs_openOrganizer {
    [self.navigationController pushViewController:[RSRoyalOrganizer new] animated:YES];
}
- (void)reloadPatches {
    NSArray<WQPatchItem *> *all=[[WQPatchManager sharedManager] allPatches];
    // New imports initiated in this view are grouped only if a single new ID
    // can be identified; existing/unidentified items remain unassigned.
    if(_importBaseline){
        if(NSDate.date.timeIntervalSince1970<=_importDeadline){
            NSMutableArray *added=[NSMutableArray new];
            for(WQPatchItem *item in all){NSString *key=rs_collection_id(item);if(key.length&&![_importBaseline containsObject:key])[added addObject:item];}
            if(added.count){if(added.count==1&&!rs_collection_for(added.firstObject).length)rs_collection_set(added.firstObject,_edition);_importBaseline=nil;}
        }else _importBaseline=nil;
    }
    NSDictionary *remoteMap=[NSUserDefaults.standardUserDefaults dictionaryForKey:@"RSRemotePatchMapV1"]?:@{};
    NSSet *remotePackages=[NSSet setWithArray:remoteMap.allValues];
    NSMutableArray<WQPatchItem *> *visible=[NSMutableArray new];NSUInteger unassigned=0;
    for(WQPatchItem *item in all){
        NSString *group=rs_collection_for(item);
        BOOL representedByServerCard=item.packageID.length&&[remotePackages containsObject:item.packageID];
        if([group isEqualToString:_edition]&&!representedByServerCard)[visible addObject:item];
        if(!group.length&&!representedByServerCard)unassigned++;
    }
    self.patches=visible;
    _summary.text=[NSString stringWithFormat:rs_tr(@"%lu en este catálogo · %lu sin asignar",@"%lu in this catalog · %lu unassigned"),(unsigned long)visible.count,(unsigned long)unassigned];
    [self.tableView reloadData];
}
- (void)documentPicker:(UIDocumentPickerViewController *)controller didPickDocumentsAtURLs:(NSArray<NSURL *> *)urls{
    NSMutableSet *before=[NSMutableSet new];for(WQPatchItem *item in [[WQPatchManager sharedManager] allPatches]){NSString *key=rs_collection_id(item);if(key.length)[before addObject:key];}
    _importBaseline=[before copy];_importDeadline=NSDate.date.timeIntervalSince1970+12;
    [super documentPicker:controller didPickDocumentsAtURLs:urls];
}
- (UITableViewCell *)tableView:(UITableView *)tableView cellForRowAtIndexPath:(NSIndexPath *)indexPath{
    if(self.patches.count==0){
        UITableViewCell *cell=[[UITableViewCell alloc] initWithStyle:UITableViewCellStyleSubtitle reuseIdentifier:nil];
        UIListContentConfiguration *content=[UIListContentConfiguration subtitleCellConfiguration];content.text=rs_tr(@"Catálogo vacío",@"Empty catalog");
        content.secondaryText=rs_tr(@"Organiza tus archivos existentes o importa uno nuevo.",@"Organize existing files or import a new one.");content.secondaryTextProperties.numberOfLines=0;
        content.image=[UIImage systemImageNamed:@"folder"];content.imageProperties.tintColor=dm_accent_color();cell.contentConfiguration=content;cell.selectionStyle=UITableViewCellSelectionStyleNone;dm_style_cell(cell);return cell;
    }
    // Preserve the original switch, its target/action and its enabled state.
    // Replace only presentation around it; no changes to the original operation.
    UITableViewCell *cell=[super tableView:tableView cellForRowAtIndexPath:indexPath];
    UIView *oldCard=cell.contentView.subviews.firstObject;
    UISwitch *toggle=nil;for(UIView *v in oldCard.subviews)if([v isKindOfClass:UISwitch.class]){toggle=(UISwitch *)v;break;}
    if(!toggle)return cell;
    WQPatchItem *item=self.patches[(NSUInteger)indexPath.row];
    [toggle removeFromSuperview];[oldCard removeFromSuperview];
    UIColor *tone=[_edition isEqualToString:@"FREE FIRE MAX"]?rs_gold():dm_accent_color();
    UIView *card=[UIView new];rs_glass(card,tone,20);card.translatesAutoresizingMaskIntoConstraints=NO;[cell.contentView addSubview:card];
    NSDictionary *published=_rsCloudByName[item.name.lowercaseString];
    if(!published){
        NSDictionary *mapping=[NSUserDefaults.standardUserDefaults dictionaryForKey:@"RSRemotePatchMapV1"]?:@{};
        for(NSString *remoteID in mapping){
            if([mapping[remoteID] isEqualToString:item.packageID]){
                published=_rsCloudByID[remoteID];
                if(published)break;
            }
        }
    }
    NSString *publishedName=[published[@"name"] isKindOfClass:NSString.class]?published[@"name"]:nil;
    NSString *visibleName=publishedName.length?publishedName:item.name;
    UIView *photo=[UIView new];photo.translatesAutoresizingMaskIntoConstraints=NO;
    photo.clipsToBounds=YES;photo.backgroundColor=rs_hex(0x041A30);
    photo.layer.cornerRadius=14;photo.layer.borderWidth=1.1;photo.layer.borderColor=rs_ice_edge(tone).CGColor;
    UIImage *localImage=rs_photo_get(rs_collection_id(item));
    UIImageView *image=[[UIImageView alloc]initWithImage:localImage?:[UIImage imageNamed:@"RSRoyalIconSource.jpg"]];
    image.frame=CGRectMake(0,0,61,61);
    image.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;
    image.contentMode=UIViewContentModeScaleAspectFill;
    image.userInteractionEnabled=NO;[photo addSubview:image];
    if([published[@"id"] isKindOfClass:NSString.class])rs_cloud_art(published[@"id"],image,nil);
    UILabel *name=rs_label([NSString stringWithFormat:@"%@%@",(item.isPasswordProtected&&!item.isUnlocked)?@"🔒 ":@"",visibleName],18,UIFontWeightBold);
    NSInteger count=MAX((NSInteger)item.rulesCount,1);
    NSString *countText=count==1?rs_tr(@"archivo",@"file"):rs_tr(@"archivos",@"files");
    NSString *bundleText=(NSString *)(item.bundleIdentifiers.firstObject?:rs_tr(@"Metadatos protegidos o no disponibles",@"Protected or unavailable metadata"));
    UILabel *info=rs_multiline([NSString stringWithFormat:@"%ld %@ · %@",(long)count,countText,bundleText],12,rs_hex(0xC0D9E9));
    // Status follows the existing item model, not the switch's provisional position.
    // The original controller reloads the model only after a successful operation.
    BOOL applied=item.isApplied;
    UIColor *stateTone=applied?rs_hex(0x37B8FF):rs_hex(0xA3C7DF);
    NSString *state=applied?rs_tr(@"✓ RS MOD · ACTIVADO",@"✓ RS MOD · ACTIVATED"):rs_tr(@"RS MOD · DESACTIVADO",@"RS MOD · DEACTIVATED");
    UIView *statusBox=[UIView new];statusBox.translatesAutoresizingMaskIntoConstraints=NO;
    statusBox.backgroundColor=[stateTone colorWithAlphaComponent:applied?.13:.08];
    statusBox.layer.cornerRadius=9;statusBox.layer.borderWidth=.68;statusBox.layer.borderColor=[stateTone colorWithAlphaComponent:.53].CGColor;
    UIImageView *stateIcon=[[UIImageView alloc] initWithImage:[UIImage systemImageNamed:applied?@"checkmark.seal.fill":@"power" withConfiguration:[UIImageSymbolConfiguration configurationWithPointSize:12 weight:UIImageSymbolWeightSemibold]]];
    stateIcon.tintColor=stateTone;stateIcon.contentMode=UIViewContentModeScaleAspectFit;[stateIcon.widthAnchor constraintEqualToConstant:16].active=YES;
    UILabel *stateLabel=rs_label(state,10.5,UIFontWeightHeavy);stateLabel.textColor=stateTone;stateLabel.minimumScaleFactor=.8;
    UIStackView *stateStack=rs_stack(@[stateIcon,stateLabel],NO,5);stateStack.alignment=UIStackViewAlignmentCenter;stateStack.translatesAutoresizingMaskIntoConstraints=NO;[statusBox addSubview:stateStack];
    [NSLayoutConstraint activateConstraints:@[[stateStack.leadingAnchor constraintEqualToAnchor:statusBox.leadingAnchor constant:7],[stateStack.trailingAnchor constraintEqualToAnchor:statusBox.trailingAnchor constant:-7],[stateStack.topAnchor constraintEqualToAnchor:statusBox.topAnchor constant:4],[stateStack.bottomAnchor constraintEqualToAnchor:statusBox.bottomAnchor constant:-4]]];
    statusBox.isAccessibilityElement=YES;statusBox.accessibilityLabel=state;
    UIStackView *text=rs_stack(@[name,info],YES,4);text.translatesAutoresizingMaskIntoConstraints=NO;[card addSubview:photo];[card addSubview:text];[card addSubview:statusBox];
    toggle.onTintColor=rs_hex(0x25CA91);toggle.tintColor=rs_hex(0x536677);toggle.backgroundColor=rs_hex(0x536677);toggle.layer.cornerRadius=15.5;toggle.translatesAutoresizingMaskIntoConstraints=NO;[card addSubview:toggle];
    UIView *divider=[UIView new];divider.backgroundColor=[rs_ice_edge(tone) colorWithAlphaComponent:.28];divider.translatesAutoresizingMaskIntoConstraints=NO;[card addSubview:divider];
    NSString *note=[published[@"description"] isKindOfClass:NSString.class]?published[@"description"]:@"";
    if(!note.length)note=rs_tr(@"Descripción disponible en Patch Studio",@"Description managed in Patch Studio");
    UIButtonConfiguration *noteCfg=[UIButtonConfiguration plainButtonConfiguration];
    noteCfg.title=note;
    noteCfg.image=[UIImage systemImageNamed:@"text.alignleft" withConfiguration:[UIImageSymbolConfiguration configurationWithPointSize:13 weight:UIImageSymbolWeightMedium]];
    noteCfg.imagePadding=7;noteCfg.titleAlignment=UIButtonConfigurationTitleAlignmentLeading;noteCfg.titleLineBreakMode=NSLineBreakByTruncatingTail;
    noteCfg.contentInsets=NSDirectionalEdgeInsetsMake(4,0,4,2);noteCfg.baseForegroundColor=note.length?rs_hex(0xE2F4FF):rs_ice_edge(tone);
    noteCfg.titleTextAttributesTransformer=^NSDictionary *(NSDictionary *incoming){NSMutableDictionary *a=[incoming mutableCopy];a[NSFontAttributeName]=[UIFont systemFontOfSize:12 weight:UIFontWeightMedium];return a;};
    UIButton *noteButton=[UIButton buttonWithConfiguration:noteCfg primaryAction:[UIAction actionWithHandler:^(UIAction *a){(void)a;}]];
    noteButton.translatesAutoresizingMaskIntoConstraints=NO;noteButton.contentHorizontalAlignment=UIControlContentHorizontalAlignmentLeading;noteButton.titleLabel.numberOfLines=2;noteButton.titleLabel.lineBreakMode=NSLineBreakByTruncatingTail;
    noteButton.accessibilityLabel=rs_tr(@"Descripción publicada en Patch Studio",@"Description published in Patch Studio");noteButton.accessibilityValue=note;noteButton.enabled=NO;[card addSubview:noteButton];
    [NSLayoutConstraint activateConstraints:@[
        [card.leadingAnchor constraintEqualToAnchor:cell.contentView.leadingAnchor constant:16],[card.trailingAnchor constraintEqualToAnchor:cell.contentView.trailingAnchor constant:-16],[card.topAnchor constraintEqualToAnchor:cell.contentView.topAnchor constant:5],[card.bottomAnchor constraintEqualToAnchor:cell.contentView.bottomAnchor constant:-5],
        [photo.leadingAnchor constraintEqualToAnchor:card.leadingAnchor constant:12],[photo.topAnchor constraintEqualToAnchor:card.topAnchor constant:12],[photo.widthAnchor constraintEqualToConstant:61],[photo.heightAnchor constraintEqualToConstant:61],
        [toggle.trailingAnchor constraintEqualToAnchor:card.trailingAnchor constant:-12],[toggle.centerYAnchor constraintEqualToAnchor:photo.centerYAnchor],
        [text.leadingAnchor constraintEqualToAnchor:photo.trailingAnchor constant:10],[text.trailingAnchor constraintEqualToAnchor:toggle.leadingAnchor constant:-8],[text.centerYAnchor constraintEqualToAnchor:photo.centerYAnchor],[text.topAnchor constraintGreaterThanOrEqualToAnchor:card.topAnchor constant:7],[text.bottomAnchor constraintLessThanOrEqualToAnchor:photo.bottomAnchor constant:3],
        [statusBox.leadingAnchor constraintEqualToAnchor:card.leadingAnchor constant:12],[statusBox.topAnchor constraintEqualToAnchor:photo.bottomAnchor constant:8],[statusBox.trailingAnchor constraintLessThanOrEqualToAnchor:card.trailingAnchor constant:-12],[statusBox.heightAnchor constraintEqualToConstant:25],
        [divider.leadingAnchor constraintEqualToAnchor:card.leadingAnchor constant:12],[divider.trailingAnchor constraintEqualToAnchor:card.trailingAnchor constant:-12],[divider.topAnchor constraintEqualToAnchor:statusBox.bottomAnchor constant:7],[divider.heightAnchor constraintEqualToConstant:.7],
        [noteButton.leadingAnchor constraintEqualToAnchor:card.leadingAnchor constant:12],[noteButton.trailingAnchor constraintEqualToAnchor:card.trailingAnchor constant:-12],[noteButton.topAnchor constraintEqualToAnchor:divider.bottomAnchor constant:1],[noteButton.bottomAnchor constraintEqualToAnchor:card.bottomAnchor constant:-4]
    ]];
    return cell;
}
@end

