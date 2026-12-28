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
    if ([value isEqual:@"FREE FIRE"] || [value isEqual:@"FREE FIRE MAX"]) {
        return value;
    }

    // Infer the display section from recognized identifiers when local
    // collection metadata is missing. Ambiguous files stay unassigned.
    BOOL standard = NO;
    BOOL max = NO;
    for (NSString *identifier in item.bundleIdentifiers) {
        NSString *normalized = identifier.lowercaseString;
        standard |= [normalized isEqualToString:@"com.dts.freefireth"];
        max |= [normalized isEqualToString:@"com.dts.freefiremax"];
    }
    if (standard == max) return @"";
    return standard ? @"FREE FIRE" : @"FREE FIRE MAX";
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
    UIStackView *_published;
    UIStackView *_column;
    NSString *_photoItemID;
    UIView *_catalogBar;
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
    self.navigationItem.rightBarButtonItems = nil;
    UIColor *tone=[_edition isEqualToString:@"FREE FIRE MAX"]?rs_gold():dm_accent_color();
    UIImageView *logo=rs_logo_view(60);logo.layer.borderColor=tone.CGColor;rs_cloud_art([_edition isEqual:@"FREE FIRE MAX"]?@"max":@"normal",logo,nil);
    UILabel *heading=rs_label(_edition,21,UIFontWeightHeavy);heading.textColor=UIColor.whiteColor;
    _summary=rs_multiline(@"",12,rs_hex(0xC2E6F5));
    UIStackView *head=rs_stack(@[logo,rs_stack(@[heading,_summary],YES,5)],NO,12);head.alignment=UIStackViewAlignmentCenter;
    UIView *panel = rs_panel(@[head],tone);
    _published = rs_stack(@[],YES,8);
    UIButton *notice = rs_notice_button(self);
    [notice.heightAnchor constraintEqualToConstant:60].active = YES;
    _column = rs_stack(@[notice,panel,_published],YES,9);
    UIView *header = [[UIView alloc] initWithFrame:CGRectMake(0,0,MAX(self.tableView.bounds.size.width,320),180)];
    _column.translatesAutoresizingMaskIntoConstraints = NO;
    [header addSubview:_column];
    [NSLayoutConstraint activateConstraints:@[
        [_column.leadingAnchor constraintEqualToAnchor:header.leadingAnchor constant:16],
        [_column.trailingAnchor constraintEqualToAnchor:header.trailingAnchor constant:-16],
        [_column.topAnchor constraintEqualToAnchor:header.topAnchor constant:8]
    ]];
    self.tableView.tableHeaderView = header;
    [self reloadPatches];
    [self rs_refreshPublished];
}
- (void)viewDidLayoutSubviews {
    [super viewDidLayoutSubviews];
    UIView *header = self.tableView.tableHeaderView;
    CGFloat width = self.tableView.bounds.size.width;
    if (!_column || !header || width <= 32) return;
    CGSize size = [_column systemLayoutSizeFittingSize:CGSizeMake(width-32,0)
        withHorizontalFittingPriority:UILayoutPriorityRequired verticalFittingPriority:UILayoutPriorityFittingSizeLevel];
    CGFloat height = ceil(size.height)+16;
    if (fabs(header.bounds.size.height-height)<.5 && fabs(header.bounds.size.width-width)<.5) return;
    header.frame = CGRectMake(0,0,width,height);
    self.tableView.tableHeaderView = header;
}
- (void)rs_refreshPublished {
    for (UIView *row in _published.arrangedSubviews.copy) [row removeFromSuperview];
    UILabel *status = rs_multiline(rs_tr(@"Consultando publicaciones…",@"Checking publications…"),14,rs_gold());
    [_published addArrangedSubview:status];
    __weak typeof(self) weakSelf = self;
    rs_published_names(_edition, ^(NSArray<NSString *> *names) {
        typeof(self) owner = weakSelf;
        if (!owner || status.superview != owner->_published) return;
        if (names) {
            status.text = [NSString stringWithFormat:rs_tr(@"PUBLICADOS  ·  %lu",@"PUBLISHED  ·  %lu"),(unsigned long)names.count];
            for (NSString *name in names) {
                UILabel *title = rs_multiline(name,16,UIColor.whiteColor);
                [owner->_published addArrangedSubview:rs_panel(@[title],dm_accent_color())];
            }
        } else {
            status.text = rs_tr(@"No se pudieron consultar las publicaciones.",@"Cannot load publications.");
            UIButton *retry = rs_action(rs_tr(@"Reintentar",@"Retry"),nil,@"arrow.clockwise",dm_accent_color(),^{ [weakSelf rs_refreshPublished]; });
            [owner->_published addArrangedSubview:retry];
        }
        [owner->_published addArrangedSubview:rs_multiline(rs_tr(@"EN ESTE IPHONE",@"ON THIS IPHONE"),14,rs_gold())];
        [owner.view setNeedsLayout];
    });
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
}
- (void)viewWillDisappear:(BOOL)animated{
    [super viewWillDisappear:animated];
    if(_catalogBar){[_catalogBar removeFromSuperview];_catalogBar=nil;self.tableView.contentInset=_oldCatalogInset;self.tableView.verticalScrollIndicatorInsets=_oldCatalogIndicatorInset;}
}
- (CGFloat)tableView:(UITableView *)tableView heightForRowAtIndexPath:(NSIndexPath *)indexPath{
    if(!self.patches.count)return [super tableView:tableView heightForRowAtIndexPath:indexPath];
    return 166;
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
    NSMutableArray<WQPatchItem *> *visible=[NSMutableArray new];NSUInteger unassigned=0;
    for(WQPatchItem *item in all){
        NSString *group=rs_collection_for(item);
        if([group isEqualToString:_edition])[visible addObject:item];
        if(!group.length)unassigned++;
    }
    self.patches=visible;
    _summary.text=[NSString stringWithFormat:rs_tr(@"%lu locales · %lu sin asignar",@"%lu local · %lu unassigned"),(unsigned long)visible.count,(unsigned long)unassigned];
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
        UIListContentConfiguration *content=[UIListContentConfiguration subtitleCellConfiguration];content.text=rs_tr(@"Sin copias locales",@"No local copies");
        content.secondaryText=rs_tr(@"Esta edición no tiene archivos guardados en el iPhone.",@"No files saved on this device for this edition.");content.secondaryTextProperties.numberOfLines=0;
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
    UIButton *photo=[UIButton buttonWithType:UIButtonTypeCustom];photo.translatesAutoresizingMaskIntoConstraints=NO;photo.clipsToBounds=YES;photo.backgroundColor=rs_hex(0x041A30);photo.layer.cornerRadius=14;photo.layer.borderWidth=1.1;photo.layer.borderColor=rs_ice_edge(tone).CGColor;
    UIImage *custom=rs_photo_get(rs_collection_id(item));
    UIImageView *image=[[UIImageView alloc] initWithImage:custom?:[UIImage imageNamed:@"RSRoyalIconSource.jpg"]];image.frame=CGRectMake(0,0,61,61);image.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;image.contentMode=UIViewContentModeScaleAspectFill;image.userInteractionEnabled=NO;[photo addSubview:image];
    UIImageView *camera=[[UIImageView alloc] initWithImage:[UIImage systemImageNamed:@"camera.fill" withConfiguration:[UIImageSymbolConfiguration configurationWithPointSize:11 weight:UIImageSymbolWeightBold]]];camera.contentMode=UIViewContentModeCenter;camera.tintColor=UIColor.whiteColor;camera.backgroundColor=rs_hex(0x0C416B);camera.layer.cornerRadius=8;camera.clipsToBounds=YES;camera.translatesAutoresizingMaskIntoConstraints=NO;camera.userInteractionEnabled=NO;[photo addSubview:camera];
    [NSLayoutConstraint activateConstraints:@[[camera.trailingAnchor constraintEqualToAnchor:photo.trailingAnchor constant:-2],[camera.bottomAnchor constraintEqualToAnchor:photo.bottomAnchor constant:-2],[camera.widthAnchor constraintEqualToConstant:22],[camera.heightAnchor constraintEqualToConstant:20]]];
    photo.accessibilityLabel=[NSString stringWithFormat:rs_tr(@"Cambiar foto de %@",@"Change photo of %@"),item.name];
    __weak typeof(self) weakSelf=self;__weak UIButton *weakPhoto=photo;
    [photo addAction:[UIAction actionWithHandler:^(UIAction *a){(void)a;[weakSelf rs_editPhoto:item anchor:weakPhoto];}] forControlEvents:UIControlEventTouchUpInside];
    UILabel *name=rs_label([NSString stringWithFormat:@"%@%@",(item.isPasswordProtected&&!item.isUnlocked)?@"🔒 ":@"",item.name],18,UIFontWeightBold);
    NSInteger count=MAX((NSInteger)item.rulesCount,1);
    UILabel *info=rs_multiline([NSString stringWithFormat:@"%ld %@ · %@",(long)count,count==1?rs_tr(@"archivo",@"file"):rs_tr(@"archivos",@"files"),item.bundleIdentifiers.firstObject?:rs_tr(@"Sin Bundle ID",@"No Bundle ID")],12,rs_hex(0xC0D9E9));
    // Status follows the existing item model, not the switch's provisional position.
    // The original controller reloads the model only after a successful operation.
    BOOL applied=item.isApplied;
    UIColor *stateTone=applied?rs_hex(0x60F4BD):rs_hex(0x9BABBF);
    NSString *state=applied?rs_tr(@"RS MOD ACTIVADO",@"RS MOD ACTIVATED"):rs_tr(@"RS MOD DESACTIVADO",@"RS MOD DEACTIVATED");
    UIView *statusBox=[UIView new];statusBox.translatesAutoresizingMaskIntoConstraints=NO;
    statusBox.backgroundColor=[stateTone colorWithAlphaComponent:applied?.13:.08];
    statusBox.layer.cornerRadius=9;statusBox.layer.borderWidth=.68;statusBox.layer.borderColor=[stateTone colorWithAlphaComponent:.53].CGColor;
    UIImageView *stateIcon=[[UIImageView alloc] initWithImage:[UIImage systemImageNamed:applied?@"checkmark.circle.fill":@"minus.circle" withConfiguration:[UIImageSymbolConfiguration configurationWithPointSize:12 weight:UIImageSymbolWeightSemibold]]];
    stateIcon.tintColor=stateTone;stateIcon.contentMode=UIViewContentModeScaleAspectFit;[stateIcon.widthAnchor constraintEqualToConstant:16].active=YES;
    UILabel *stateLabel=rs_label(state,10.5,UIFontWeightHeavy);stateLabel.textColor=stateTone;stateLabel.minimumScaleFactor=.8;
    UIStackView *stateStack=rs_stack(@[stateIcon,stateLabel],NO,5);stateStack.alignment=UIStackViewAlignmentCenter;stateStack.translatesAutoresizingMaskIntoConstraints=NO;[statusBox addSubview:stateStack];
    [NSLayoutConstraint activateConstraints:@[[stateStack.leadingAnchor constraintEqualToAnchor:statusBox.leadingAnchor constant:7],[stateStack.trailingAnchor constraintEqualToAnchor:statusBox.trailingAnchor constant:-7],[stateStack.topAnchor constraintEqualToAnchor:statusBox.topAnchor constant:4],[stateStack.bottomAnchor constraintEqualToAnchor:statusBox.bottomAnchor constant:-4]]];
    statusBox.isAccessibilityElement=YES;statusBox.accessibilityLabel=state;
    UIStackView *text=rs_stack(@[name,info],YES,4);text.translatesAutoresizingMaskIntoConstraints=NO;[card addSubview:photo];[card addSubview:text];[card addSubview:statusBox];
    toggle.onTintColor=rs_hex(0x25CA91);toggle.translatesAutoresizingMaskIntoConstraints=NO;[card addSubview:toggle];
    UIView *divider=[UIView new];divider.backgroundColor=[rs_ice_edge(tone) colorWithAlphaComponent:.28];divider.translatesAutoresizingMaskIntoConstraints=NO;[card addSubview:divider];
    NSString *note=rs_note_get(rs_collection_id(item));
    UIButtonConfiguration *noteCfg=[UIButtonConfiguration plainButtonConfiguration];
    noteCfg.title=note.length?note:rs_tr(@"Añadir texto personal",@"Add personal text");
    noteCfg.image=[UIImage systemImageNamed:@"square.and.pencil" withConfiguration:[UIImageSymbolConfiguration configurationWithPointSize:13 weight:UIImageSymbolWeightMedium]];
    noteCfg.imagePadding=7;noteCfg.titleAlignment=UIButtonConfigurationTitleAlignmentLeading;noteCfg.titleLineBreakMode=NSLineBreakByTruncatingTail;
    noteCfg.contentInsets=NSDirectionalEdgeInsetsMake(4,0,4,2);noteCfg.baseForegroundColor=note.length?rs_hex(0xE2F4FF):rs_ice_edge(tone);
    noteCfg.titleTextAttributesTransformer=^NSDictionary *(NSDictionary *incoming){NSMutableDictionary *a=[incoming mutableCopy];a[NSFontAttributeName]=[UIFont systemFontOfSize:12 weight:UIFontWeightMedium];return a;};
    UIButton *noteButton=[UIButton buttonWithConfiguration:noteCfg primaryAction:[UIAction actionWithHandler:^(UIAction *a){(void)a;[weakSelf rs_editNote:item];}]];
    noteButton.translatesAutoresizingMaskIntoConstraints=NO;noteButton.contentHorizontalAlignment=UIControlContentHorizontalAlignmentLeading;noteButton.titleLabel.numberOfLines=2;noteButton.titleLabel.lineBreakMode=NSLineBreakByTruncatingTail;
    noteButton.accessibilityLabel=rs_tr(@"Editar texto de la tarjeta",@"Edit card text");noteButton.accessibilityValue=note;noteButton.enabled=rs_collection_id(item).length>0;[card addSubview:noteButton];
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
