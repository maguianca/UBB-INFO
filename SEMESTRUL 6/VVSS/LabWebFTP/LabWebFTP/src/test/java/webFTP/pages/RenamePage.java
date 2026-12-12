package webFTP.pages;

import net.serenitybdd.core.annotations.findby.FindBy;
import net.serenitybdd.core.pages.WebElementFacade;
import net.thucydides.core.pages.PageObject;

public class RenamePage extends PageObject {

    @FindBy(css = "input[name^='newfilenames'], input[type='text']")
    private WebElementFacade newNameInput;

    @FindBy(css = "a[title='Submit (accesskey v)'], input[value='Submit']")
    private WebElementFacade submitButton;

    @FindBy(css = "a[title='Back (accesskey b)'], a[href*='state=browse']")
    private WebElementFacade backButton;

    public void enter_new_name(String newName) {
        newNameInput.waitUntilVisible().type(newName);
    }

    public void click_submit() {
        submitButton.click();
    }

    public void click_back() {
        try { Thread.sleep(1000); } catch (InterruptedException e) {}
        backButton.waitUntilVisible().click();
    }
}
