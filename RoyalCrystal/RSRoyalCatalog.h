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
static NSUInteger rs_collection_count(NSString *edition){
    NSUInteger count=0;
    for(WQPatchItem *item in [[WQPatchManager sharedManager] allPatches]){
        if([rs_collection_for(item) isEqualToString:edition?:@""])count++;
    }return count;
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
@interface RSRoyalCatalogController : WQPatchesViewController
- (instancetype)initWithEdition:(NSString *)edition;
@end
@implementation RSRoyalCatalogController {
    NSString *_edition;
    NSSet<NSString *> *_importBaseline;
    NSTimeInterval _importDeadline;
    UILabel *_summary;
}
- (instancetype)initWithEdition:(NSString *)edition{
    if((self=[super init])){_edition=[edition copy];}
    return self;
}
- (void)viewDidLoad {
    [super viewDidLoad];self.title=_edition;
    self.navigationItem.largeTitleDisplayMode=UINavigationItemLargeTitleDisplayModeNever;
    UIBarButtonItem *plus=self.navigationItem.rightBarButtonItem;
    __weak typeof(self) weakSelf=self;
    UIBarButtonItem *organize=[[UIBarButtonItem alloc] initWithImage:[UIImage systemImageNamed:@"folder.badge.gearshape"] primaryAction:[UIAction actionWithHandler:^(UIAction *__unused action){
        typeof(self) me=weakSelf;if(me)[me.navigationController pushViewController:[RSRoyalOrganizer new] animated:YES];
    }] menu:nil];
    organize.accessibilityLabel=rs_tr(@"Organizar catálogos",@"Organize catalogs");
    self.navigationItem.rightBarButtonItems=plus?@[plus,organize]:@[organize];
    UIColor *tone=[_edition isEqualToString:@"FREE FIRE MAX"]?rs_gold():dm_accent_color();
    UILabel *heading=rs_label(_edition,22,UIFontWeightHeavy);heading.textColor=tone;
    _summary=rs_multiline(@"",13,UIColor.whiteColor);
    UIButton *button=rs_action(rs_tr(@"Organizar archivos",@"Organize files"),rs_tr(@"Asignar a Normal o MAX",@"Assign to Standard or MAX"),@"folder.fill",tone,^{typeof(self) me=weakSelf;if(me)[me.navigationController pushViewController:[RSRoyalOrganizer new] animated:YES];});
    UIView *panel=rs_panel(@[heading,_summary,button],tone);
    UIView *header=[[UIView alloc] initWithFrame:CGRectMake(0,0,MAX(self.tableView.bounds.size.width,320),165)];
    panel.translatesAutoresizingMaskIntoConstraints=NO;[header addSubview:panel];
    [NSLayoutConstraint activateConstraints:@[[panel.leadingAnchor constraintEqualToAnchor:header.leadingAnchor constant:16],[panel.trailingAnchor constraintEqualToAnchor:header.trailingAnchor constant:-16],[panel.topAnchor constraintEqualToAnchor:header.topAnchor constant:8],[panel.bottomAnchor constraintEqualToAnchor:header.bottomAnchor constant:-7]]];
    self.tableView.tableHeaderView=header;
    RSRoyalAtmosphere *fx=[RSRoyalAtmosphere new];fx.frame=header.bounds;fx.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;[header addSubview:fx];
    [self reloadPatches];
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
    UITableViewCell *cell=[super tableView:tableView cellForRowAtIndexPath:indexPath];
    UIView *card=cell.contentView.subviews.firstObject;
    if(card)rs_glass(card,[_edition isEqualToString:@"FREE FIRE MAX"]?rs_gold():dm_accent_color(),20);
    return cell;
}
@end
