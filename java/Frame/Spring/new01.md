```java
@Controller: 
        标注展示层组件(Bean),但是目前该功能与 @Component 相同,
        用来创建处理http请求的对象Spring4之后加入的注解，原来在@Controller中返回json需要@ResponseBody来配合，
        如果直接用@RestController替代@Controller就不需要再配置@ResponseBody，默认返回json格式
```
```java
@RequestMapping
    类定义处: 提供初步的请求映射信息，相对于 WEB 应用的根目录。方法处: 提供进一步的细分映射信息，相对于类定义处的 URL。
@RequestParam
    用于将请求参数区数据映射到功能处理方法的参数上，如果接口传递过来的参数名和接收的不一致，可以可以用如下的方式进行接收。
@ModelAttribute
    示列1：用在有返回的方法上:
            当ModelAttribute设置了value，方法返回的值会以这个value为key，以参数接受到的值作为value，存入到Model中，如下面的方法执行之后，最终相当于 model.addAttribute("user_name", name);
            假如 @ModelAttribute没有自定义value，则相当于model.addAttribute("name", name);  
                @ModelAttribute(value="user_name")
                public String itemParameter(@RequestParam(value = "channel", required = false) String name,Model model,HttpServletResponse response) {
                        return name;
                        }
    示列2：用在没返回的方法上，需要手动增加model.addAttribute()方法
                @ModelAttribute
                public String itemParameter(@RequestParam(value = "channel", required = false) String name,Model model,HttpServletResponse response) {
                        model.addAttribute("name",name);
                        }
    示列3：标记在方法的参数上
        会将客户端传递过来的参数按名称注入到指定对象中，并且会将这个对象自动加入ModelMap中，便于View层使用.
                @RequestMapping(value = {"/ajax/itemPackageDetail/{partNumber:[\\d]+}","/ajax/itemPackageDetail/{supplierCode:[\\d]+}/{partNumber:[\\d]+}"})
                public String queryPackageDetail(@RequestParam(value = "callback", required = false) String callback,
                        @PathVariable("partNumber") String partNumber,
                        @ModelAttribute("supplierCode") String supplierCode,
                        @RequestParam(value = "channel", required = false) String channel,
                        HttpServletResponse response) {}
@PathVariable("partNumber")
        通过 @PathVariable 可以将URL中占位符参数{partNumber}绑定到处理器类的方法形参中@PathVariable(“partNumber“)
```
```java
@Service:    
        标注业务层组件(Bean),但是目前该功能与 @Component 相同
@Repository: 
        标注存储层组件(Bean)
        import org.springframework.stereotype.Repository;
            为了让 Spring 能够扫描类路径中的类并识别出 @Repository 注解，需要在 XML 配置文件中启用Bean 的自动扫描功能，这可以通过<context:component-scan/>实现
@Repository 只能标注在 DAO 类上呢？这是因为该注解的作用不只是将类识别为Bean，同时它还能将所标注的类中抛出的数据访问异常封装为 Spring 的数据访问异常类型。Spring本身提供了一个丰富的并且是与具体的数据访问技术无关的数据访问异常结构，用于封装不同的持久层框架抛出的异常，使得异 常独立于底层的框架。
```
```java
@Component 
        是一个泛化的概念，仅仅表示一个组件 (Bean) ，可以作用在任何层次
@Transactional
        通常添加在service层
             a.所谓事务是指一组逻辑操作单元即一组sql语句。
                当这个单元中的一部分操作失败,整个事务回滚，只有全部正确才完成提交。
                判断事务是否配置成功的关键点在于出现异常时事务是否会回滚。
             b.如果我们的事务注解@Transactional加在dao层，那么只要与数据库做增删改，就要提交一次事务，
               如此做事务的特性就发挥不出来，尤其是事务的 一致性，当出现并发问题是，用户从数据库查到的数据都会有所偏差。
               一般的时候，我们的service层可以调用多个dao层，我们只需要在service层加一个事务 注解@Transactional，
               这样我们就可以一个事务处理多个请求，事务的特性也会充分的发挥出来。
@Qualifier注解
        qualifier的意思是合格者，通过这个标示，表明了哪个实现类才是我们所需要的。
        当EmployeeService接口有两个serviceImp类service1 和service2时
        如果使用@Autowired对EmployeeService进行注入时，spring会因为不知道该绑定哪个实现类而报错。需要使用@Qualifier进行区分
@Autowired和@Resource区别：
        a. @Autowired 是spring提供的注释,默认按byType注入。byName需要与@Qualifier("对象名")连用
            用来装配bean，可以写在字段上，或者方法上。默认情况下必须要求依赖对象必须存在，如果要允许null值，可以设置它的required属性为false，
            例如：@Autowired(required=false)
        b. @Resource 是JAVA2EE提供的，同时支持byType和byName注入,默认按byName注入,如果默认情况下找不到就按类型找(name属性解析为bean的名字，
            而type属性则解析为bean的类型,如果既不指定name也不指定type属性，这时将通过反射机制使用byName自动注入策略)
            推荐使用：@Resource注解在字段上，这样就不用写setter方法了，并且这个注解是属于J2EE的，减少了与spring的耦合。这样代码看起就比较优雅。一般常用@Autowired
@Resource装配顺序:
        a.如果同时指定了name和type，则从Spring上下文中找到唯一匹配的bean进行装配，找不到则抛出异常
        b.如果指定了name，则从上下文中查找名称（id）匹配的bean进行装配，找不到则抛出异常
        c.如果指定了type，则从上下文中找到类型匹配的唯一bean进行装配，找不到或者找到多个，都会抛出异常
        d.如果既没有指定name，又没有指定type，则自动按照byName方式进行装配；如果没有匹配，则回退为一个原始类型进行匹配，如果匹配则自动装配；
@Scope
         a.singleton:单例模式,全局有且仅有一个实例
         b.prototype:原型模式,每次获取Bean的时候会有一个新的实例
         c.request:request表示该针对每一次HTTP请求都会产生一个新的bean，同时该bean仅在当前HTTP request内有效
         d.session:session作用域表示该针对每一次HTTP请求都会产生一个新的bean，同时该bean仅在当前HTTP session内有效
         e.global session:只在portal应用中有用，给每一个 global http session 新建一个Bean实例

```